/* SPDX-License-Identifier: GPL-3.0-only
 * Rainbow mode's selectable friend groups and controls, against the real firmware in the native web emulator. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "felucca_web.c"

static const uint8_t themes[4][11] = {
    {4, 74, 67, 15, 27, 68, 62, 66, 64, 84, 56},
    {21, 8, 17, 30, 18, 28, 70, 59, 58, 46, 0},
    {14, 61, 63, 45, 93, 91, 51, 97, 37, 0, 0},
    {20, 16, 94, 96, 65, 19, 39, 36, 24, 1, 0}
};
static const uint8_t lengths[4] = {11, 10, 9, 10};

static void settle(void)
{
    uint32_t i;
    for (i = 0; i < 20u; i++)
        web_render(1024u);
}

static int member(uint32_t theme, uint32_t friend)
{
    uint32_t i;
    for (i = 0; i < lengths[theme]; i++)
        if (themes[theme][i] == friend)
            return 1;
    return 0;
}

int main(void)
{
    uint32_t t, bpm, friend;
    web_nor_erase();
    web_boot();
    settle();
    assert(web_kid_friend() == themes[0][0]);        /* Magic Forest: Unicorn */
    for (t = 0; t < 4u; t++) {
        assert(web_kid_friend() == themes[t][0]);
        web_enc(2u, 1);                              /* PRESETS: next friend in this world */
        settle();
        assert(web_kid_friend() == themes[t][1]);
        web_enc(2u, -1);                             /* and back */
        settle();
        assert(web_kid_friend() == themes[t][0]);
        web_buttons(1u << B_HOME);
        settle();
        web_buttons(0);
        settle();
        assert(member(t, web_kid_friend()));         /* HOME surprise stays in the world */
        web_enc(0u, 1);                              /* SELECT: next world */
        settle();
        assert(web_kid_friend() == themes[(t + 1u) % 4u][0]);
    }
    bpm = (uint32_t)song.g[G_BPM];
    friend = web_kid_friend();
    web_buttons(1u << B_PLAY);
    web_enc(0u, 1);                                  /* PLAY + SELECT: tempo, not theme */
    settle();
    assert((uint32_t)song.g[G_BPM] == bpm + 5u);
    assert(web_kid_friend() == friend);
    web_buttons(0);
    settle();
    puts("Rainbow themes: startup, four-theme cycle, PRESETS both ways, HOME surprise and PLAY+SELECT tempo passed.");
    return 0;
}
