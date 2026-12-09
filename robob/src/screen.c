#include "main.h"
#include "api.h"
#include "pros/apix.h"
#include <stdio.h>

LV_IMAGE_DECLARE(lobster);

LV_IMAGE_DECLARE(judgeholden);

LV_IMAGE_DECLARE(bibiblue);

void drawLobsterImage() {

    printf("drawLobsterImage()");

    lv_obj_t * img = lv_image_create(lv_screen_active());

    lv_image_set_src(img, (const void *)&lobster);

    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
}

void drawJudgeImage() {
    printf("drawJudgeImage()");

    lv_obj_t *img = lv_image_create(lv_screen_active());

    lv_image_set_src(img, (const void *)&judgeholden);

    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
}

void drawBibiImage()
{
    printf("drawBibiImage()");

    lv_obj_t *img = lv_image_create(lv_screen_active());

    lv_image_set_src(img, (const void *)&bibiblue);

    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
}