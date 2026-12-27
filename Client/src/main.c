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

#include "cclass.h"
#include "global_flags.h"
#include "localized_text.h"
#include "raylib.h"
#include <string.h>

#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)
#define BOOL_STR_0 "false"
#define BOOL_STR_1 "true"
#define BOOL_STR_HELPER(x) BOOL_STR_##x
#define BOOL_STR(x) BOOL_STR_HELPER(x)

#define WINDOW_TITLE "Meme Mayhem | Version: " STR(MM_VERSION) \
" | Is Source Modded: " BOOL_STR(MM_IS_SOURCE_MODDED)

// raygui impl
#define RAYGUI_IMPLEMENTATION

#include "raylib_includes.h"
#include "display.h"
#include "asset_system.h"
#include "scene_manager.h"
#include "main_menu.h"
#include "error_system.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdnoreturn.h>


char *current_scene_id = NULL;
SceneManager *scene_manager = NULL;


/*
NOTE(A-Boring-Square): this is temporary
and should be freed as soon as posible as we only use it to bootstrap the
main menu sadly we do have to waste some memory as this does have to stay
around for the program's lifetime as we could switch back to the main menu
for lots of reasons at any time 
*/
AssetRegistry *bootstrap_registry = NULL;
void *bootstrap_asset_package = NULL;
size_t bootstrap_asset_package_size;

/*
NOTE(A-Boring-Square): this is unused currently
TODO(A-Boring-Square): actualy load the game's asset registry
this should live until the end of the program
*/
AssetRegistry *asset_registry = NULL;


static void Init(void) {

    bool did_create_package = CreateAssetPackage(
        "Assets",
        &bootstrap_asset_package,
        &bootstrap_asset_package_size
    );

    if (did_create_package == false) {
        ShutdownDisplay();
        FailGracefully("main.c:Init | Could not create an asset package for bootstrap");
    }

    InitDisplay(VIRTUAL_WIDTH, VIRTUAL_HEIGHT, WINDOW_TITLE);

    GuiLoadStyle("Assets/MemeMayhemGuiStyle.rgs");

    FILE *manifest_file = fopen("Assets/manifest.csv", "r");

    if (manifest_file == NULL) {
        ShutdownDisplay();
        FailGracefully("main.c:Init | Failed to open bootstrap manifest file");
    }

    fseek(manifest_file, 0, SEEK_END);
    long file_size = ftell(manifest_file);
    rewind(manifest_file);
    
    char *content = malloc(file_size + 1);
    
    if (content == NULL) {
        ShutdownDisplay();
        FailGracefully("main.c:Init | could not allocate memory for a string");
    }
    
    size_t bytes_read = fread(content, 1, file_size, manifest_file);
    content[bytes_read] = '\0';
    fclose(manifest_file);

    bootstrap_registry = malloc(sizeof(AssetRegistry));

    if (bootstrap_registry == NULL) {
        ShutdownDisplay();
        FailGracefully("main.c:Init | could not allocate memory for the bootstrap registry");
    }

    bool did_create_registry = AssetRegistryInit(
        bootstrap_registry,
        bootstrap_asset_package,
        bootstrap_asset_package_size,
        content,
        (size_t)file_size
    );

    free(content);

    if (did_create_registry == false) {
        ShutdownDisplay();
        FailGracefully("main.c:Init.c | could not create an asset registry");
    }

    int codepoints[95 + 256];
    int count = 0;

    for (int i = 32; i <= 126; i++) codepoints[count++] = i;
    for (int i = 0x0400; i <= 0x04FF; i++) codepoints[count++] = i;


    GuiSetFont(
        AssetRegistryGetFont(
            bootstrap_registry,
            4000,
            20,
            codepoints,count
        )
    );

    #ifdef NDEBUG
    ToggleBorderlessWindowed();
    #endif

    SetTargetFPS(MM_FPS_CAP);

    scene_manager = NEW(SceneManager);

    if (scene_manager == NULL) {
        ShutdownDisplay();
        FailGracefully(
            "main.c:Init | Could not allocate memory for the scene manager\n"
        );
    }

    Scene main_menu_scene = CreateMainMenuScene();

    bool add_scene_ok = METHOD_CALL(
        scene_manager,
        AddScene,
        main_menu_scene,
        MAIN_MENU_SCENE_ID
    );

    if (add_scene_ok == false) {
        ShutdownDisplay();
        FailGracefully(
            "main.c:Init | Could not setup the scene for the Main Menu"
        );
    }

    bool switch_scene_ok = METHOD_CALL(scene_manager, SwitchScene, MAIN_MENU_SCENE_ID);

    if (switch_scene_ok == false) {
        ShutdownDisplay();
        FailGracefully(
            "main.c:Init | Could not switch scenes to the Main Menu"
        );
    }
    current_scene_id = MAIN_MENU_SCENE_ID;
}

static void Shutdown(void) {
    DELETE(SceneManager, scene_manager);

    AssetRegistryShutdown(bootstrap_registry);
    free(bootstrap_asset_package);
    free(bootstrap_registry);
    
    // TODO(A-Boring-Square): add the unload for the game client registry
    // alongside the bootstrap registry
    // AssetRegistryUnloadAll()

    ShutdownDisplay();
}

int main() {
    Init();

    void *scene_data;

    MainMenuSceneData main_menu_data = { 0 };
    bool should_quit = false;

    while (!WindowShouldClose() && !should_quit) {
        DisplayBeginFrame();
        ClearBackground(BLACK);

        if (current_scene_id != NULL && strcmp(current_scene_id, MAIN_MENU_SCENE_ID) == 0) {
            main_menu_data.button_pressed = MAIN_MENU_NO_BUTTON;

            bool run_ok = METHOD_CALL(scene_manager, RunScene, &main_menu_data); 
            if (!run_ok) {
                CrashAndBurn();
            }

            switch (main_menu_data.button_pressed) {
                case MAIN_MENU_PLAY_BUTTON:
                    // METHOD_CALL(scene_manager, SwitchScene, GAME_SCENE_ID);
                    // current_scene_id = GAME_SCENE_ID;
                    break;
                case MAIN_MENU_CREDITS_BUTTON:
                    // METHOD_CALL(scene_manager, SwitchScene, CREDITS_SCENE_ID);
                    // current_scene_id = CREDITS_SCENE_ID;
                    break;
                case MAIN_MENU_QUIT_BUTTON:
                    should_quit = true;
                    break;
                default:
                    break;
            }
        }

        #ifndef NDEBUG
        DrawFPS(0, 0);
        #endif
        DisplayEndFrame();
    }

    Shutdown();
    return 0;
}
