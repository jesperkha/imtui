#pragma once

#include <ncurses.h>

typedef struct Context
{
    WINDOW **ptr;
    int len;
    int cap;
} Context;

typedef struct Box
{
    WINDOW *window;
    int x;
    int y;
    int width;
    int height;
} Box;

void imtui_init(void);
void imtui_quit(void);

Context imtui_create_context(void);
void imtui_render_context(Context *ctx);
void imtui_free_context(Context *ctx);

void imtui_text(Box box, int x, int y, const char *text);
void imtui_text_inverted(Box box, int x, int y, const char *text);
int imtui_text_wrap(Box box, int x, int y, int max_w, const char *text);

Box imtui_box(Context *ctx, int x, int y, int width, int height);

Box imtui_textbox(Context *ctx, int x, int y, int width, const char *title, const char *text);

#define IMTUI_IMPLEMENTATION
#ifdef IMTUI_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>

void imtui_init(void)
{
    initscr();            // Start ncurses mode
    noecho();             // Don't echo typed characters
    cbreak();             // Disable line buffering
    keypad(stdscr, TRUE); // Enable arrow keys
}

void imtui_quit(void)
{
    endwin();
}

void imtui_ctx_add(Context *ctx, Box box)
{
    ctx->ptr[ctx->len] = box.window;
    ctx->len++;
}

Context imtui_create_context(void)
{
#define _CTX_CAP (128)
    return (Context){
        .ptr = (WINDOW **)malloc(sizeof(void *) * _CTX_CAP),
        .len = 0,
        .cap = _CTX_CAP,
    };
}

Box imtui_box(Context *ctx, int x, int y, int width, int height)
{
    Box b = (Box){
        .window = newwin(height, width, y, x),
        .x = x,
        .y = y,
        .width = width,
        .height = height,
    };

    box(b.window, 0, 0);
    imtui_ctx_add(ctx, b);
    return b;
}

void imtui_render_context(Context *ctx)
{
    for (int i = 0; i < ctx->len; i++)
        wrefresh(ctx->ptr[i]);
}

void imtui_free_context(Context *ctx)
{
    for (int i = 0; i < ctx->len; i++)
        delwin(ctx->ptr[i]);

    ctx->len = 0;
    free(ctx->ptr);
    ctx->ptr = NULL;
}

void imtui_text(Box box, int x, int y, const char *text)
{
    mvwprintw(box.window, y, x, "%s", text);
}

void imtui_text_inverted(Box box, int x, int y, const char *text)
{
    wattron(box.window, A_REVERSE);
    mvwprintw(box.window, y, x, "%s", text);
    wattroff(box.window, A_REVERSE);
}

char imtui_get_input(Box box)
{
    return (char)wgetch(box.window);
}

int _num_lines(int max_w, const char *text)
{
    size_t len = strlen(text);
    int curx = 0;
    int lines = 1;

    for (size_t i = 0; i < len; i++) {
        if (text[i] == '\n' || (curx >= max_w && text[i] == ' ')) {
            lines++;
            curx = 0;
            continue;
        }
        if (curx >= max_w) {
            lines++;
            curx = 0;
        }
        curx++;
    }

    return lines;
}

int imtui_text_wrap(Box box, int x, int y, int max_w, const char *text) {
    size_t len = strlen(text);
    int curx = x, cury = y;
    int lines = 1;

    for (size_t i = 0; i < len; i++) {
        if (text[i] == '\n' || (curx - x >= max_w && text[i] == ' ')) {
            cury++;
            lines++;
            curx = x;
            continue;
        }

        if (curx - x >= max_w) {
            // If a word is too long, break in middle
            cury++;
            lines++;
            curx = x;
        }

        mvwaddch(box.window, cury, curx, text[i]);
        curx++;
    }

    return lines;
}

Box imtui_textbox(Context *ctx, int x, int y, int width, const char *title, const char *text)
{
    int pad = 1;
    int max_w = width-2-pad*2;
    int height = _num_lines(max_w, text) + 2 + pad*2;
    Box box = imtui_box(ctx, x, y, width + pad * 2, height);
    if (title != NULL)
        imtui_text(box, 1 + pad, 0, title);
    imtui_text_wrap(box, 1 + pad, 1 + pad, max_w, text);
    return box;
}

#endif
