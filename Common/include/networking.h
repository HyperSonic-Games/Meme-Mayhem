/*
HyperSonic Games Non-Commercial Source License (HSG-NCSL)
Copyright (c) 2026 HyperSonic-Games

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation
files (the “Software”), to use, copy, modify, and distribute the Software, subject to the terms below.

1. Permissions
You may:
* Use the Software for any non-commercial purpose.
* Copy and redistribute the Software in source or binary form.
* Modify the Software and create derivative works (“Mods”).

2. Non-Commercial Restriction
The Software and all derivative works (“Mods”) may not be used for any Commercial Purpose. “Commercial Purpose”
means any use intended to generate revenue or monetary compensation, directly or indirectly, including but not limited to:
* Selling the Software or Mods.
* Charging access, subscription, or usage fees.
* Placing the Software or Mods behind paywalls or gated access.
* Bundling with paid products or services.
* Monetizing distribution or access in any form.

Exceptions: This restriction does not prohibit free distribution, open-source sharing, or the receipt of voluntary financial donations
(such as tips, Ko-fi, or Patreon support), provided that such donations are strictly optional
and do not restrict, delay, time-gate, or block access to the Software, Mods, updates, or specific features.

3. Mod Requirements
All Mods or derivative works must:
* Be distributed under terms that allow free use, modification, and redistribution.
* Clearly state they are based on HyperSonic-Games Software.
* Clearly differentiate themselves from the original Software (name, branding, and description must not imply official status).
* Include this license or a reference to it.
* Mods must not imply endorsement, sponsorship, or official affiliation with HyperSonic-Games unless explicitly authorized in writing.

4. Attribution
All copies or substantial portions of the Software must include the original copyright notice and this license.

5. Upstream Contributions
HyperSonic-Games may, at its sole discretion, incorporate fixes, improvements, or other contributions from Mods into the official Software.
By making a Mod or contribution publicly available,
the author grants HyperSonic-Games a non-exclusive, perpetual, irrevocable, royalty-free, worldwide license to use, modify,
and distribute that contribution within the official Software. 

When incorporated, attribution will be provided in-source as:
// Contribution by: [NAME]
// Description: [SHORT DESCRIPTION]

No obligation exists to review, accept, or include any contribution.

6. Branding and Trademark
This license does not grant any rights to use “HyperSonic Games” as a trademark, brand name, or endorsement identity.
Separate permission is required for official branding or affiliation.

7. Warranty Disclaimer
The Software is provided “AS IS”, without warranty of any kind, express or implied. The authors are not liable for any damages arising from its use.

8. Termination
Any violation of the Non-Commercial Restriction, Mod Requirements, or attribution requirements automatically terminates this license.
*/
#ifndef MEME_MAYHEM_COMMON_NETWORKING_H
#define MEME_MAYHEM_COMMON_NETWORKING_H

#include "enet/enet.h"
#include "raylib.h"
#include <stdint.h>
#include <stdbool.h>
#include "global_flags.h"

#define ENET_MODE_SERVER ENET_HOST_ANY

#define NETWORKING_MAX_STATIC_TEXT_LEN 255

typedef enum {
    CHANNEL_RELIABLE_SYSTEM = 0, // Handshake, join/leave, action auth, disconnect
    CHANNEL_UNRELIABLE_GAMEPLAY, // High-frequency inputs & world state snapshots
    CHANNEL_ASSET_TRANSFER, // Dedicated channel for asset sync
    NETWORKING_CHANNEL_COUNT
} NetworkingChannel;

typedef enum {
    // Connection
    MESSAGE_TYPE_CLIENT_ASK_CONNECT = 0,
    MESSAGE_TYPE_SERVER_ACK_CONNECT_REQUEST,
    MESSAGE_TYPE_SERVER_REJECT_CONNECT_REQUEST,

    // Asset synchronization
    MESSAGE_TYPE_CLIENT_REQUEST_ASSET_DOWNLOAD,
    MESSAGE_TYPE_SERVER_REJECT_ASSET_DOWNLOAD_REQUEST,
    MESSAGE_TYPE_SERVER_SEND_ASSET_DATA,

    // Player Notifications
    MESSAGE_TYPE_SERVER_PLAYER_JOINED,
    MESSAGE_TYPE_SERVER_PLAYER_LEFT,

    // Gameplay
    MESSAGE_TYPE_CLIENT_SEND_INPUT,
    MESSAGE_TYPE_CLIENT_SEND_ACTION_REQUEST,
    MESSAGE_TYPE_SERVER_AUTHORIZE_ACTION,
    MESSAGE_TYPE_SERVER_SEND_GAME_STATE,
    MESSAGE_TYPE_SERVER_SEND_GAME_EVENT,

    // Disconnect
    MESSAGE_TYPE_CLIENT_DISCONNECT,
    MESSAGE_TYPE_SERVER_DISCONNECT,

    MESSAGE_TYPE_COUNT
} MessageType;

typedef struct {
    uint32_t version_number;
    bool is_source_modded;
    char player_name[MAX_PLAYER_NAME_LEN];
} ClientAskConnectData;

typedef struct {
    uint8_t assigned_player_id;
    uint16_t tick_rate;
    uint32_t asset_manifest_hash;
} ServerAckConnectData;

typedef struct {
    uint32_t version_number;
    bool is_source_modded;
    char reason[NETWORKING_MAX_STATIC_TEXT_LEN];
} ServerRejectConnectData;

typedef struct {
    uint32_t client_manifest_hash;
} ClientRequestAssetDownloadData;

typedef struct {
    char reason[NETWORKING_MAX_STATIC_TEXT_LEN];
} ServerRejectAssetDownloadRequestData;

typedef struct {
    uint32_t manifest_size;
    uint32_t archive_size;
    uint8_t data[];
} ServerSendAssetDataData;

typedef struct {
    uint8_t player_id;
    char name[MAX_PLAYER_NAME_LEN];
} ServerPlayerJoinedData;

typedef struct {
    uint8_t player_id;
    char name[MAX_PLAYER_NAME_LEN];
    char reason[NETWORKING_MAX_STATIC_TEXT_LEN];
} ServerPlayerLeftData;

typedef struct {
    uint32_t input_sequence;
    Vector2 movement_delta;
    float rotation_delta;
} ClientSendInput;

#define CLIENT_BUTTON_INPUT_CLEAR_BITS 0x00 // 00000000 (0) - Nothing pressed
#define CLIENT_BUTTON_INPUT_LEFT_CLICK (1 << 0) // 00000001 (1)
#define CLIENT_BUTTON_INPUT_RIGHT_CLICK (1 << 1) // 00000010 (2)
#define CLIENT_BUTTON_INPUT_RELOAD (1 << 2) // 00000100 (4)
#define CLIENT_BUTTON_INPUT_INTERACT (1 << 3) // 00001000 (8)

typedef struct {
    uint32_t action_sequence;
    Vector2 mouse_position;
    Vector2 player_position;
    uint8_t buttons;
} ClientSendActionRequest;

typedef struct {
    uint32_t action_sequence;
    bool can_do_action;
    char deny_reason[NETWORKING_MAX_STATIC_TEXT_LEN];
} ServerAuthorizeAction;

typedef struct {
    Vector2 position;
    uint16_t angle; // Quantized degrees (0 - 65535 -> 0.0f - 360.0f)
    uint8_t player_id;
    char name[MAX_PLAYER_NAME_LEN];
} NetworkingPlayerState;

typedef struct {
    uint32_t server_tick;
    uint8_t player_count;
    NetworkingPlayerState player_states[MAX_SUPORTED_PLAYERS];
} ServerSendGameState;

typedef enum {
    GAME_EVENT_NONE = 0,
    GAME_EVENT_PLAYER_DAMAGED,
    GAME_EVENT_PLAYER_DIED,
    GAME_EVENT_ITEM_SPAWNED,
} GameEventType;

typedef struct {
    GameEventType event_type;
    uint8_t source_player_id;
    uint8_t target_player_id;
    Vector2 position;
    int32_t value;
} ServerSendGameEventData;

typedef struct {
    char reason[NETWORKING_MAX_STATIC_TEXT_LEN];
} ClientDisconnectData;

typedef struct {
    char reason[NETWORKING_MAX_STATIC_TEXT_LEN];
} ServerDisconnectData;

// In Memory Packet Container
typedef struct {
    uint32_t type;
    uint32_t size;
    uint8_t data[];
} SerializedPacket;

#endif // MEME_MAYHEM_COMMON_NETWORKING_H
