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
#include "display.h"
#include "raylib.h"
#include "raylib_includes.h"
#include <math.h>

static RenderTexture2D target = {0};
static Rectangle destRect = {0};
static float scale = 1.0f;
static int lastScreenWidth = 0;
static int lastScreenHeight = 0;

static void UpdateDisplayScaling(int screenWidth, int screenHeight) {
    lastScreenWidth = screenWidth;
    lastScreenHeight = screenHeight;

    // find the largest whole number multiplier that fits the window
    float rawScale = fminf(
        (float)screenWidth / VIRTUAL_WIDTH,
        (float)screenHeight / VIRTUAL_HEIGHT
    );

    scale = fmaxf(1.0f, floorf(rawScale));

    // center the integer scaled canvas inside the window
    destRect = (Rectangle){
        floorf((screenWidth - (VIRTUAL_WIDTH * scale)) * 0.5f),
        floorf((screenHeight - (VIRTUAL_HEIGHT * scale)) * 0.5f),
        VIRTUAL_WIDTH * scale,
        VIRTUAL_HEIGHT * scale
    };
}

void InitDisplay(int windowWidth, int windowHeight, const char *title) {
    unsigned int flags = FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_ALWAYS_RUN;
    #ifndef NDEBUG
        flags |= FLAG_WINDOW_RESIZABLE;
    #endif

    SetConfigFlags(flags);
    InitWindow(windowWidth, windowHeight, title);
    SetWindowMinSize(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
    SetExitKey(KEY_NULL);

    target = LoadRenderTexture(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    UpdateDisplayScaling(GetScreenWidth(), GetScreenHeight());
}

void ShutdownDisplay(void) {
    if (IsWindowReady()) {
        if (target.id > 0) {
            UnloadRenderTexture(target);
            target = (RenderTexture2D){0};
        }
        CloseWindow();
    }
}

void DisplayBeginFrame(void) {
    #ifndef NDEBUG
    if (IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
    }
    #endif
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    if (screenWidth != lastScreenWidth || screenHeight != lastScreenHeight) {
        UpdateDisplayScaling(screenWidth, screenHeight);
    }

    BeginTextureMode(target);
}

void DisplayEndFrame(void) {
    EndTextureMode();

    BeginDrawing();
    
    ClearBackground(BLACK);

    Rectangle source = {
        0.0f,
        0.0f,
        (float)target.texture.width,
        (float)-target.texture.height
    };
    
    DrawTexturePro(
        target.texture,
        source,
        destRect,
        (Vector2){0, 0},
        0.0f,
        WHITE
    );
    
    EndDrawing();
}

Vector2 DisplayGetMousePosition(void) {
    Vector2 mouse = GetMousePosition();
    return (Vector2){
        (mouse.x - destRect.x) / scale,
        (mouse.y - destRect.y) / scale
    };
}
