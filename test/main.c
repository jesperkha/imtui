#include <ncurses.h>
#include "../imtui.h"

int main(void)
{
    imtui_init();

    Context ctx = imtui_create_context();

    Box dialog = imtui_textbox(&ctx, 10, 10, 30, "Textbox", "Hello this is my awesome textbox which i would like to share with you!");

    imtui_render_context(&ctx);

    imtui_get_input(dialog);

    imtui_free_context(&ctx);
    imtui_quit();
    return 0;
}
