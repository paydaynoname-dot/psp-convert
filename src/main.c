
#include <pspgu.h>
#include <pspgum.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspkernel.h>
#include <math.h>
#include <string.h>

PSP_MODULE_INFO("Geometry Dash PSP Demo", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_W 480
#define SCREEN_H 272
#define GROUND_Y 220.0f

typedef struct {
    float x, y, w, h;
} Rect;

static unsigned int __attribute__((aligned(16))) list[262144];

static float playerY = GROUND_Y - 28;
static float velocityY = 0;
static float obstacleX = 520;
static float speed = 3.0f;
static int onGround = 1;
static int gameOver = 0;
static int score = 0;

static void drawRect(float x, float y, float w, float h,
                     unsigned int color) {
    sceGuColor(color);
    sceGuDisable(GU_TEXTURE_2D);

    typedef struct {
        unsigned short u, v;
        float x, y, z;
    } Vertex;

    Vertex *v = (Vertex *)sceGuGetMemory(2 * sizeof(Vertex));

    v[0].x = x;     v[0].y = y;     v[0].z = 0;
    v[1].x = x + w; v[1].y = y + h; v[1].z = 0;

    sceGuDrawArray(GU_SPRITES,
        GU_VERTEX_32BITF | GU_TRANSFORM_2D,
        2, 0, v);
}

static void resetGame(void) {
    playerY = GROUND_Y - 28;
    velocityY = 0;
    obstacleX = 520;
    onGround = 1;
    gameOver = 0;
    score = 0;
}

int main(void) {
    sceGuInit();

    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, (void *)0, 512);
    sceGuDispBuffer(SCREEN_W, SCREEN_H,
                    (void *)0x88000, 512);
    sceGuDepthBuffer((void *)0x110000, 512);
    sceGuOffset(2048 - SCREEN_W / 2,
                2048 - SCREEN_H / 2);
    sceGuViewport(2048, 2048, SCREEN_W, SCREEN_H);
    sceGuScissor(0, 0, SCREEN_W, SCREEN_H);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(GU_TRUE);

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    while (1) {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1);

        if (gameOver) {
            if (pad.Buttons & PSP_CTRL_CROSS) {
                resetGame();
            }
        } else {
            if ((pad.Buttons & PSP_CTRL_CROSS) && onGround) {
                velocityY = -11.5f;
                onGround = 0;
            }

            velocityY += 0.55f;
            playerY += velocityY;

            if (playerY >= GROUND_Y - 28) {
                playerY = GROUND_Y - 28;
                velocityY = 0;
                onGround = 1;
            }

            obstacleX -= speed;

            if (obstacleX < -30) {
                obstacleX = 520;
                score++;
                if (speed < 6.0f) speed += 0.1f;
            }

            if (obstacleX < 100 &&
                obstacleX + 25 > 70 &&
                playerY + 28 > GROUND_Y - 28) {
                gameOver = 1;
            }
        }

        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xFF17102B);
        sceGuClear(GU_COLOR_BUFFER_BIT);

        drawRect(0, 0, 480, 220, 0xFF29204D);
        drawRect(0, 220, 480, 52, 0xFF202020);

        for (int i = 0; i < 10; i++) {
            drawRect(i * 50, 220, 2, 52, 0xFF555555);
        }

        drawRect(70, playerY, 28, 28, 0xFF00D9FF);
        drawRect(76, playerY + 6, 6, 6, 0xFFFFFFFF);
        drawRect(87, playerY + 6, 6, 6, 0xFFFFFFFF);

        drawRect(obstacleX, 195, 25, 25, 0xFF00FF77);
        drawRect(obstacleX + 8, 203, 9, 17, 0xFF17102B);

        if (gameOver) {
            drawRect(90, 90, 300, 70, 0xFF202020);
            drawRect(120, 110, 240, 8, 0xFFFF4444);
        }

        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
