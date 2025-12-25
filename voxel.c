#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "dos/dos.h"

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200
#define SCALE_FACTOR 100

/****************************************************************************/
/* BUFFERS FOR HEIGHTMAP & COLORMAP                                         */
/****************************************************************************/
uint8_t* heightmap = NULL;  // Buffer/array to hold height values (1024*1024)
uint8_t* colormap = NULL;   // Buffer/array to hold color values (1024*1024)

typedef struct {
    float x;        // x position on the map
    float y;        // y position on the map
    float height;   // height of the camera
    float angle;    // camera angle (radians, clockwise)
    float horizon;  // offset of the horizon (looking up-down)
    float zfar;     // distance of the camera looking forward
} camera_t;

camera_t camera = {
    .x = 512.0,
    .y = 512.0,
    .height = 150.0,
    .angle = 1.5 * 3.141592,  // => 270 degrees
    .horizon = 100.0,
    .zfar = 600.0};

/****************************************************************************/
/* PROCESS KEYBOARD INPUT                                                   */
/****************************************************************************/
void processinput() {
    if (keystate(KEY_UP)) {
        camera.x += cos(camera.angle);
        camera.y += sin(camera.angle);
    }
    if (keystate(KEY_DOWN)) {
        camera.x -= cos(camera.angle);
        camera.y -= sin(camera.angle);
    }
    if (keystate(KEY_LEFT)) {
        camera.angle -= 0.01;
    }
    if (keystate(KEY_RIGHT)) {
        camera.angle += 0.01;
    }
    if (keystate(KEY_E)) {
        camera.height++;
    }
    if (keystate(KEY_D)) {
        camera.height--;
    }
    if (keystate(KEY_Q)) {
        camera.horizon += 1.5;
    }
    if (keystate(KEY_W)) {
        camera.horizon -= 1.5;
    }
}

/****************************************************************************/
/* MAIN                                                                     */
/****************************************************************************/
int main(int argc, char* args[]) {
    setvideomode(videomode_320x200);

    // Load the GIF files and load colormap and heightmap buffers
    uint8_t palette[256 * 3];
    int map_width, map_height, pal_count;
    colormap = loadgif("assets/maps/gif/map2.color.gif", &map_width, &map_height, &pal_count, palette);
    heightmap = loadgif("assets/maps/gif/map2.height.gif", &map_width, &map_height, NULL, NULL);

    for (int i = 0; i < pal_count; i++) {
        setpal(i, palette[3 * i + 0], palette[3 * i + 1], palette[3 * i + 2]);
    }
    setpal(0, 36, 36, 56);

    setdoublebuffer(1);
    uint8_t* framebuffer = screenbuffer();

    while (!shuttingdown()) {
        waitvbl();
        clearscreen();

        processinput();
        float sinangle = sin(camera.angle);

        float cosangle = cos(camera.angle);

        // (img2)
        float plx = cosangle * camera.zfar + sinangle * camera.zfar;
        float ply = sinangle * camera.zfar - cosangle * camera.zfar;

        float prx = cosangle * camera.zfar - sinangle * camera.zfar;
        float pry = sinangle * camera.zfar + cosangle * camera.zfar;

        // Loop rays from left to right
        // (img3)
        for (int i = 0; i < SCREEN_WIDTH; i++) {
            float delta_x = (plx + (prx - plx) / SCREEN_WIDTH * i) / camera.zfar;
            float delta_y = (ply + (pry - ply) / SCREEN_WIDTH * i) / camera.zfar;

            float rx = camera.x;
            float ry = camera.y;

            float max_height = SCREEN_HEIGHT;

            for (int z = 1; z < camera.zfar; z++) {
                rx += delta_x;
                ry += delta_y;

                // Find the offset that we have to go and fetch values from the heightmap
                int mapoffset = (1024 * ((int)(ry) & 1023)) + ((int)(rx) & 1023);

                // Project heights and find the height on-screen (img4)
                int proj_height = (int)((camera.height - heightmap[mapoffset]) / z * SCALE_FACTOR + camera.horizon);

                if (proj_height < 0) {
                    proj_height = 0;
                }
                if (proj_height > SCREEN_HEIGHT) {
                    proj_height = SCREEN_HEIGHT - 1;
                }

                // Only render the terrain pixels if the new projected height is taller than the previous max-height
                if (proj_height < max_height) {
                    // Draw pixels from previous max-height until the new projected height
                    for (int y = proj_height; y < max_height; y++) {
                        framebuffer[(SCREEN_WIDTH * y) + i] = (u_int8_t)colormap[mapoffset];
                    }
                    max_height = proj_height;
                }
            }
        }

        int x = 160;
        int y = 100;
        framebuffer[(SCREEN_WIDTH * y) + x] = 0x50;  // https://github.com/emiravan/voxel-space/blob/main/assets/screenshot-01.png

        framebuffer = swapbuffers();

        if (keystate(KEY_ESCAPE)) break;
    }
    return EXIT_SUCCESS;
}
