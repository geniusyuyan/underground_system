#include "drivers.h"
#include "lv_port_disp_template.h"
#include "lv_port_indev_template.h"
#define CANVAS_SIZE 4096    // 画布边长 4096x4096（可根据内存改 2048/8192）
#define COLOR_FORMAT LV_COLOR_FORMAT_RGB565  // 16位色，占用内存小

void display(void);
void LED_control(void);

lv_obj_t* display0;
lv_obj_t* canvas;
static lv_color_t canvas_buf[CANVAS_SIZE * CANVAS_SIZE];

int main(void)
{
	sys_init();
		
	rcu_periph_clock_enable(RCU_GPIOA);
	gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3);
	gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3);
	gpio_bit_reset(GPIOA, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3); 
		
	lv_init();
	lv_port_disp_init();
	lv_port_indev_init();
	display();

	display0 = lv_obj_create(NULL);
	lv_obj_set_style_border_width(display0, 0, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(display0, 0, LV_PART_MAIN);
	lv_obj_set_scrollbar_mode(display0, LV_SCROLLBAR_MODE_OFF);
	lv_obj_set_scroll_dir(display0, LV_DIR_ALL);
	lv_obj_set_scroll_snap(display0, LV_SCROLL_SNAP_NONE);
	//无边界滚动
	lv_obj_set_scroll_limit(display0, LV_DIR_TOP, -LV_COORD_MAX);
    lv_obj_set_scroll_limit(display0, LV_DIR_BOTTOM, LV_COORD_MAX);
    lv_obj_set_scroll_limit(display0, LV_DIR_LEFT, -LV_COORD_MAX);
    lv_obj_set_scroll_limit(display0, LV_DIR_RIGHT, LV_COORD_MAX);
	canvas = lv_canvas_create(display0);
	lv_canvas_set_buffer(canvas, canvas_buf, CANVAS_SIZE, CANVAS_SIZE, COLOR_FORMAT);

	while(1)
	{
			
		delay_us(2000);
		lv_timer_handler();
		LED_control();
			
	}
}
