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

#include "global_flags.h"
#include "raylib.h"

#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)
#define BOOL_STR_0 "false"
#define BOOL_STR_1 "true"
#define BOOL_STR_HELPER(x) BOOL_STR_##x
#define BOOL_STR(x) BOOL_STR_HELPER(x)

#define WINDOW_TITLE "Meme Maymem | Version: " STR(MM_VERSION) \
" | Is Source Modded: " BOOL_STR(MM_IS_SOURCE_MODDED)

// raygui impl
#define RAYGUI_IMPLEMENTATION

#include "raylib_includes.h"
#include "display.h"

#include "scene_manager.h"

#include "main_menu.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

void CrashAndBurn(void) {
    fprintf(
        stderr,
        "Well this is not suposed to happen...\nplease report this to us at https://discord.com/invite/AFD9KwPCXk"
    );
    abort();
}

void FailGracefuly(const char* err_msg) {
    ShutdownDisplay();
    fprintf(
        stderr,
        "%s", err_msg
    );
    exit(EXIT_FAILURE);
}

char *current_scene_id = NULL;
SceneManager *scene_manager = NULL;

void Init(void) {
    InitDisplay(VIRTUAL_WIDTH, VIRTUAL_HEIGHT, WINDOW_TITLE);
    #ifdef NDEBUG
    ToggleBorderlessWindowed();
    #endif
    SetTargetFPS(120);

    scene_manager = NEW(SceneManager);

    if (scene_manager == NULL) {
        fprintf(
            stderr,
            "main.c:Init | Could not allocate memory for the scene manager\n"
        );
        exit(EXIT_FAILURE);
    }

}

int main() {
    Init();

    while(!WindowShouldClose()) {



        // Draw FPS in debug mode and also clear the screen
        DisplayBeginFrame();
        ClearBackground(BLACK);
        #ifndef NDEBUG
        DrawFPS(0, 0);
        #endif
        DisplayEndFrame();
        
    }

    return 0;
}
