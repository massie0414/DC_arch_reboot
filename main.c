/*
 * arch_reboot サンプル (KallistiOS / Dreamcast)
 *
 * 画面にメッセージを表示し、10秒のカウントダウン後、
 * またはコントローラの START ボタンが押されたら arch_reboot() で
 * Dreamcast を再起動します。
 *
 *   START : すぐに再起動
 *   A     : カウントダウンの一時停止 / 再開
 */

#include <kos.h>
#include <arch/arch.h>
#include <dc/biosfont.h>
#include <dc/maple.h>
#include <dc/maple/controller.h>
#include <stdio.h>

#define SCREEN_W        640
#define COUNTDOWN_SEC   10

/* 指定した文字位置 (列, 行) に文字列を描画する (行の高さ = BFONT_HEIGHT) */
static void draw_text(int col, int row, const char *str) {
    uint16_t *dst = vram_s + (row * BFONT_HEIGHT * SCREEN_W) + (col * BFONT_THIN_WIDTH);
    bfont_draw_str(dst, SCREEN_W, true, str);
}

/* 押された瞬間のボタンだけを返す */
static uint32_t read_pressed(uint32_t *prev) {
    uint32_t now = 0;
    maple_device_t *cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);

    if(cont) {
        cont_state_t *st = (cont_state_t *)maple_dev_status(cont);
        if(st)
            now = st->buttons;
    }

    uint32_t pressed = now & ~(*prev);
    *prev = now;
    return pressed;
}

int main(int argc, char **argv) {
    char line[64];
    uint32_t prev_buttons = 0;
    int remaining_ms = COUNTDOWN_SEC * 1000;
    int paused = 0;
    int last_shown = -1;
    int last_paused = -1;

    (void)argc;
    (void)argv;

    vid_set_mode(DM_640x480, PM_RGB565);
    vid_clear(0, 0, 64);

    draw_text(2, 2,  "KallistiOS arch_reboot() sample");
    draw_text(2, 4,  "START : reboot now");
    draw_text(2, 5,  "A     : pause / resume countdown");

    printf("arch_reboot sample started\n");

    for(;;) {
        uint32_t pressed = read_pressed(&prev_buttons);

        if(pressed & CONT_START)
            break;

        if(pressed & CONT_A)
            paused = !paused;

        if(!paused)
            remaining_ms -= 100;

        if(remaining_ms <= 0)
            break;

        int sec = (remaining_ms + 999) / 1000;
        if(sec != last_shown || paused != last_paused) {
            snprintf(line, sizeof(line), "Reboot in %2d sec %s",
                     sec, paused ? "(paused) " : "         ");
            draw_text(2, 8, line);
            printf("%s\n", line);
            last_shown = sec;
            last_paused = paused;
        }

        thd_sleep(100);
    }

    draw_text(2, 8, "Rebooting...                  ");
    printf("calling arch_reboot()\n");
    thd_sleep(500);

    /* Dreamcast を再起動する (この関数は戻らない) */
    arch_reboot();

    return 0; /* ここには到達しない */
}
