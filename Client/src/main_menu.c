/*
HyperSonic Games Non-Commercial Source License (HSG-NCSL)

Copyright (c) 2026 HyperSonic-Games

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the “Software”), to use,
copy, modify, and distribute the Software, subject to the terms below.

1. Permissions
You may:
* Use the Software for any non-commercial purpose.
* Copy and redistribute the Software in source or binary form.
* Modify the Software and create derivative works (“Mods”).

2. Non-Commercial Restriction
The Software and all derivative works (“Mods”) may not be used for any
Commercial Purpose.

“Commercial Purpose” means any use intended to generate revenue or monetary
compensation, directly or indirectly, including but not limited to:
* Selling the Software or Mods.
* Charging access, subscription, or usage fees.
* Placing the Software or Mods behind paywalls or gated access.
* Bundling with paid products or services.
* Monetizing distribution or access in any form.

Exceptions:
This restriction does not prohibit free distribution, open-source sharing, or
the receipt of voluntary financial donations (such as tips, Ko-fi, or Patreon
support), provided that such donations are strictly optional and do not
restrict, delay, time-gate, or block access to the Software, Mods, updates, or
specific features.

3. Mod Requirements
All Mods or derivative works must:
* Be distributed under terms that allow free use, modification, and redistribution.
* Clearly state they are based on HyperSonic-Games Software.
* Clearly differentiate themselves from the original Software (name, branding,
  and description must not imply official status).
* Include this license or a reference to it.
* Mods must not imply endorsement, sponsorship, or official affiliation with
  HyperSonic-Games unless explicitly authorized in writing.

4. Attribution
All copies or substantial portions of the Software must include the original
copyright notice and this license.

5. Upstream Contributions
HyperSonic-Games may, at its sole discretion, incorporate fixes, improvements,
or other contributions from Mods into the official Software.

By making a Mod or contribution publicly available, the author grants
HyperSonic-Games a non-exclusive, perpetual, irrevocable, royalty-free,
worldwide license to use, modify, and distribute that contribution within
the official Software.

When incorporated, attribution will be provided in-source as:
// Contribution by: [NAME]
// Description: [SHORT DESCRIPTION]

No obligation exists to review, accept, or include any contribution.

6. Branding and Trademark
This license does not grant any rights to use “HyperSonic Games” as a trademark,
brand name, or endorsement identity. Separate permission is required for
official branding or affiliation.

7. Warranty Disclaimer
The Software is provided “AS IS”, without warranty of any kind, express or
implied. The authors are not liable for any damages arising from its use.

8. Termination
Any violation of the Non-Commercial Restriction, Mod Requirements, or
attribution requirements automatically terminates this license.
*/

#include "display.h"
#include "raylib.h"
#include "raylib_includes.h"
#include "main_menu.h"
#include "scene_manager.h"
#include "localized_text.h"
#include <stdlib.h>
#include <string.h>

#define LOGO_TEXTURE_PATH "Assets/IconsAndLogos/MemeMayhemLogo.png"
#define SPLASH_FILE_PATH  "Assets/splash.txt"

typedef struct MainMenuInternalState {
    Texture2D logo;
    char *splash_text;
    bool show_splash_window;
    Rectangle splash_window_rect;
    int splash_font_size;
} MainMenuInternalState;

static char *LoadRandomSplashText(const char *file_path) {
    char *file_data = LoadFileText(file_path);
    if (file_data == NULL) {
        return NULL;
    }

    int line_count = 0;
    char *cursor = file_data;
    while (*cursor != '\0') {
        char *line_end = strchr(cursor, '\n');
        size_t len = line_end ? (size_t)(line_end - cursor) : strlen(cursor);
        if (len > 0 && cursor[0] != '\r') {
            line_count++;
        }
        if (!line_end) break;
        cursor = line_end + 1;
    }

    if (line_count == 0) {
        UnloadFileText(file_data);
        return NULL;
    }

    int target_index = GetRandomValue(0, line_count - 1);
    int current_index = 0;
    char *result = NULL;

    cursor = file_data;
    while (*cursor != '\0') {
        char *line_end = strchr(cursor, '\n');
        size_t len = line_end ? (size_t)(line_end - cursor) : strlen(cursor);

        if (len > 0 && cursor[len - 1] == '\r') {
            len--;
        }

        if (len > 0) {
            if (current_index == target_index) {
                result = malloc(len + 1);
                if (result != NULL) {
                    memcpy(result, cursor, len);
                    result[len] = '\0';
                }
                break;
            }
            current_index++;
        }

        if (!line_end) break;
        cursor = line_end + 1;
    }

    UnloadFileText(file_data);
    return result;
}

static char *WrapSplashText(
    const char *text,
    float max_width,
    int font_size,
    int *out_line_count
) {
    if (text == NULL || text[0] == '\0') {
        if (out_line_count != NULL) *out_line_count = 0;
        return NULL;
    }

    Font font = GuiGetFont();
    float spacing = (float)GuiGetStyle(DEFAULT, TEXT_SPACING);
    size_t text_len = strlen(text);
    char *wrapped = malloc((text_len * 2) + 2);
    if (wrapped == NULL) return NULL;

    size_t output = 0;
    int lines = 1;
    float line_width = 0.0f;

    for (size_t i = 0; i < text_len;) {
        if (text[i] == '\r') {
            i++;
            continue;
        }

        if (text[i] == '\n') {
            wrapped[output++] = '\n';
            lines++;
            line_width = 0.0f;
            i++;
            continue;
        }

        int codepoint_bytes = 0;
        int codepoint = GetCodepoint(text + i, &codepoint_bytes);
        if (codepoint_bytes <= 0 || (size_t)codepoint_bytes > text_len - i) {
            codepoint_bytes = 1;
            codepoint = (unsigned char)text[i];
        }

        char glyph[5] = { 0 };
        memcpy(glyph, text + i, (size_t)codepoint_bytes);
        float glyph_width = MeasureTextEx(
            font,
            glyph,
            (float)font_size,
            spacing
        ).x;

        if (line_width > 0.0f && line_width + glyph_width > max_width) {
            wrapped[output++] = '\n';
            lines++;
            line_width = 0.0f;

            // avoid starting a new visual line with a space after wrapping.
            if (codepoint == ' ') {
                i += (size_t)codepoint_bytes;
                continue;
            }
        }

        memcpy(wrapped + output, text + i, (size_t)codepoint_bytes);
        output += (size_t)codepoint_bytes;
        line_width += glyph_width;
        i += (size_t)codepoint_bytes;
    }

    wrapped[output] = '\0';
    if (out_line_count != NULL) *out_line_count = lines;
    return wrapped;
}

float MeasureWrappedTextHeight(int line_count, int font_size) {
    float line_spacing = (float)GuiGetStyle(DEFAULT, TEXT_LINE_SPACING);
    return (line_count * ((float)font_size + line_spacing)) + 8.0f;
}

static bool init_scene(Scene *self) {
    if (self == NULL) {
        return false;
    }

    MainMenuInternalState *state = malloc(sizeof(MainMenuInternalState));
    if (state == NULL) {
        return false;
    }

    state->logo = LoadTexture(LOGO_TEXTURE_PATH);
    state->splash_text = LoadRandomSplashText(SPLASH_FILE_PATH);

    state->show_splash_window = (state->splash_text != NULL);

    const float win_width = 480.0f;
    const float title_bar_height = 24.0f;
    const float padding = 16.0f;
    const float inner_width = win_width - (padding * 2.0f);
    const float max_window_height = VIRTUAL_HEIGHT - 24.0f;
    const float max_text_height = max_window_height - title_bar_height - (padding * 2.0f);
    int base_font_size = GuiGetStyle(DEFAULT, TEXT_SIZE);
    int wrapped_line_count = 0;
    char *wrapped_text = NULL;
    float text_height = 0.0f;

    state->splash_font_size = base_font_size;
    for (int font_size = base_font_size; font_size >= 8; font_size--) {
        wrapped_text = WrapSplashText(
            state->splash_text,
            inner_width,
            font_size,
            &wrapped_line_count
        );

        if (wrapped_text == NULL) {
            break;
        }
        text_height = MeasureWrappedTextHeight(wrapped_line_count, font_size);

        if (text_height <= max_text_height) {
            state->splash_font_size = font_size;
            break;
        }
        free(wrapped_text);
        wrapped_text = NULL;
    }

    if (wrapped_text != NULL) {
        free(state->splash_text);
        state->splash_text = wrapped_text;
    }

    if (text_height < 48.0f) text_height = 48.0f;
    float win_height = title_bar_height + (padding * 2.0f) + text_height;
    if (win_height > max_window_height) win_height = max_window_height;

    state->splash_window_rect = (Rectangle){
        .x = (VIRTUAL_WIDTH - win_width) / 2.0f,
        .y = (VIRTUAL_HEIGHT - win_height) / 2.0f,
        .width = win_width,
        .height = win_height
    };

    self->data = state;
    return true;
}

static bool run_scene(Scene *self, void *data) {
    if (self == NULL || data == NULL) {
        return false;
    }

    MainMenuInternalState *state = (MainMenuInternalState *)self->data;

    // draw centered logo pinned near the top
    const int logo_top_margin = 20;
    float content_bottom_y = (float)logo_top_margin;

    if (state != NULL && state->logo.id != 0) {
        int logo_x = (VIRTUAL_WIDTH - state->logo.width) / 2;
        DrawTexture(state->logo, logo_x, logo_top_margin, WHITE);
        content_bottom_y = (float)(logo_top_margin + state->logo.height);
    }

    // draw menu buttons centered in the space below the logo
    if (state != NULL && state->show_splash_window) {
        GuiLock();
    }

    const float button_width = 160.0f;
    const float button_height = 40.0f;
    const float button_spacing = 12.0f;
    const float min_top_gap = 16.0f;

    const float total_height = (button_height * 3.0f) + (button_spacing * 2.0f);
    const float available_height = VIRTUAL_HEIGHT - content_bottom_y;
    float start_y = content_bottom_y + ((available_height - total_height) / 2.0f);

    if (start_y < content_bottom_y + min_top_gap) {
        start_y = content_bottom_y + min_top_gap;
    }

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

    if (GuiButton(play_button, GetLocalizedString(STRINGID_MAIN_MENU_PLAY))) {
        ((MainMenuSceneData *)data)->button_pressed = MAIN_MENU_PLAY_BUTTON;
    }

    if (
        GuiButton(
            credits_button,
            GetLocalizedString(STRINGID_MAIN_MENU_CREDITS)
        )
    ) {
        ((MainMenuSceneData *)data)->button_pressed = MAIN_MENU_CREDITS_BUTTON;
    }

    if (GuiButton(quit_button, GetLocalizedString(STRINGID_MAIN_MENU_QUIT))) {
        ((MainMenuSceneData *)data)->button_pressed = MAIN_MENU_QUIT_BUTTON;
    }
    
    GuiUnlock();

    // draw floating splash window on top of everything
    if (state != NULL && state->show_splash_window && state->splash_text != NULL) {
        DrawRectangle(
            0,
            0,
            VIRTUAL_WIDTH,
            VIRTUAL_HEIGHT,
            Fade(
                BLACK,
                0.45f
            )
        );

        if (GuiWindowBox(state->splash_window_rect, "Splash")) {
            state->show_splash_window = false;
        }
        const float title_bar_height = 24.0f;
        const float padding = 16.0f;
        Rectangle text_bounds = {
            .x = state->splash_window_rect.x + padding,
            .y = state->splash_window_rect.y + title_bar_height + padding,
            .width = state->splash_window_rect.width - (padding * 2.0f),
            .height = state->splash_window_rect.height - title_bar_height - (padding * 2.0f)
        };

        Font splash_font = GuiGetFont();

        float splash_font_size = (float)state->splash_font_size;

        float splash_spacing = (float)GuiGetStyle(DEFAULT, TEXT_SPACING);

        float line_height = splash_font_size + (float)GuiGetStyle(
            DEFAULT,
            TEXT_LINE_SPACING
        );

        const char *line_start = state->splash_text;
        float draw_y = text_bounds.y;

        while (
            *line_start != '\0'
            && draw_y + line_height
            <= text_bounds.y + text_bounds.height + 1.0f
        ) {
            const char *line_end = strchr(line_start, '\n');
            size_t line_len = line_end ? (size_t)(line_end - line_start) : strlen(line_start);
            char *line = malloc(line_len + 1);

            if (line == NULL) break;
            memcpy(line, line_start, line_len);
            line[line_len] = '\0';

            Vector2 measured = MeasureTextEx(
                splash_font,
                line,
                splash_font_size,
                splash_spacing
            );

            DrawTextEx(
                splash_font,
                line,
                (Vector2){
                    text_bounds.x + (text_bounds.width - measured.x) * 0.5f,
                    draw_y
                },
                splash_font_size, splash_spacing, WHITE
            );
            free(line);

            draw_y += line_height;

            if (line_end == NULL) {
                break;
            }

            line_start = line_end + 1;
        }
    }
    return true;
}

static bool cleanup_scene(Scene *self) {
    if (self == NULL) {
        return false;
    }
    if (self->data != NULL) {
        MainMenuInternalState *state = (MainMenuInternalState *)self->data;
        if (state->logo.id != 0) {
            UnloadTexture(state->logo);
        }
        if (state->splash_text != NULL) {
            free(state->splash_text);
        }
        free(state);
        self->data = NULL;
    }
    return true;
}

Scene CreateMainMenuScene(void) {
    Scene scene;
    scene.data = NULL;
    scene.init_scene = init_scene;
    scene.run_scene = run_scene;
    scene.cleanup_scene = cleanup_scene;
    return scene;
}