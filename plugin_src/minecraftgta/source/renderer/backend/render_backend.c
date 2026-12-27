#include "render_backend.h"

static volatile int render_ready = 0;

int MinecraftRender_Initialize(void)
{
    render_ready = 0;

    /*
     * GPU backend initialization will be added here.
     * Do not install hooks until the target APIs are verified.
     */

    return 0;
}

void MinecraftRender_Shutdown(void)
{
    render_ready = 0;
}

int MinecraftRender_IsReady(void)
{
    return render_ready;
}
