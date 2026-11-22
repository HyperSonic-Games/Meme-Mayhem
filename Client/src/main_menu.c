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
#include <stdint.h>
#include <stdlib.h>


#include "raylib_includes.h"

#include "main_menu.h"

#include "scene_manager.h"

#include "localized_text.h"

#include <stdint.h>


#define MAIN_MENU_NO_BUTTON UINT8_C(0)

#define MAIN_MENU_PLAY_BUTTON UINT8_C(1)

#define MAIN_MENU_CREDITS_BUTTON UINT8_C(2)

#define MAIN_MENU_QUIT_BUTTON UINT8_C(3)

bool init_scene(Scene *self) {

    self->data = NULL;

    return true;
}

bool run_scene(Scene *self, void *data) {
    if (self == NULL || data == NULL) {
        return false;
    }

    DisplayBeginFrame();

    const float button_width = 160.0f;
    const float button_height = 40.0f;
    const float button_spacing = 12.0f;

    const float total_height = (button_height * 3.0f) + (button_spacing * 2.0f);
    const float start_y = (VIRTUAL_HEIGHT - total_height) / 2.0f;
    const float button_x = (VIRTUAL_WIDTH - button_width) / 2.0f;

    Rectangle play_button = {
        .x = button_x,
        .y = start_y,
        .width = button_width,
        .height = button_height
    };

    Rectangle credits_button = {
        .x = button_x,
        .y = start_y + button_height + button_spacing,
        .width = button_width,
        .height = button_height
    };

    Rectangle quit_button = {
        .x = button_x,
        .y = start_y + (button_height + button_spacing) * 2.0f,
        .width = button_width,
        .height = button_height
    };

    if (
        GuiButton(
            play_button,
            GetLocalizedString(STRINGID_MAIN_MENU_PLAY)
        )
    ) {
        ((MainMenuSceneData*)data)->button_pressed = MAIN_MENU_PLAY_BUTTON;
    }

    if (
        GuiButton(
            credits_button,
            GetLocalizedString(STRINGID_MAIN_MENU_CREDITS)
        )
    ) {
        ((MainMenuSceneData*)data)->button_pressed = MAIN_MENU_CREDITS_BUTTON;
    }

    if (
        GuiButton(
            quit_button,
            GetLocalizedString(STRINGID_MAIN_MENU_QUIT)
        )
    ) {
        ((MainMenuSceneData*)data)->button_pressed = MAIN_MENU_CREDITS_BUTTON;
    }

    DisplayEndFrame();

    return true;
}

bool cleanup_scene(Scene *self) {
    if (self == NULL) {
        return false;
    }
    return true;
}

Scene CreateMainMenuScene(void) {
    Scene scene;

    scene.init_scene = init_scene;
    scene.run_scene = run_scene;
    scene.cleanup_scene = cleanup_scene;

    return scene;
}