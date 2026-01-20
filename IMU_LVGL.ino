//Liberías
#include "lvgl_port.h"
#include "FastIMU.h"

// ------------------------------------
/* Definiciones IMU */
// ------------------------------------
#define IMU_ADDRESS 0x6B    //Change to the address of the IMU
#define PERFORM_CALIBRATION //Comment to disable startup calibration
QMI8658 IMU;               //Change to the name of any supported IMU! 

calData calib = { 0 };  //Calibration data
AccelData accelData;    //Sensor data
GyroData gyroData;
MagData magData;

// ------------------------------------
/* Función IMU */
// ------------------------------------
void lvgl_qmi8658_ui_init(lv_obj_t *parent);

// ------------------------------------
/* Programa LVGL*/
// ------------------------------------

float min_x=0;
float max_x=0;

float min_y=0;
float max_y=0;

float min_z=0;
float max_z=0;

lv_obj_t * label_accel_x;
lv_obj_t * label_accel_y;
lv_obj_t * label_accel_z;

lv_obj_t * label_value_accel_x;
lv_obj_t * label_value_accel_y;
lv_obj_t * label_value_accel_z;

lv_obj_t *bar_accel_x; 
lv_obj_t *bar_accel_y; 
lv_obj_t *bar_accel_z;

lv_obj_t *btn_reset;
lv_obj_t *btn_label_reset;

lv_obj_t *btn_calibrartion;
lv_obj_t *btn_label_calibration;

void IMU_LVGL(void){
    
    // Label X -----------------------------------
    label_accel_x = lv_label_create(lv_scr_act());
    lv_label_set_text(label_accel_x, "ACELERACION X");
    lv_obj_align(label_accel_x, LV_ALIGN_CENTER, 0, -130);
    lv_obj_set_style_text_font(label_accel_x, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Bar X
    bar_accel_x = lv_bar_create(lv_scr_act());
    lv_obj_set_size(bar_accel_x, 150, 25);
    lv_obj_align(bar_accel_x, LV_ALIGN_CENTER, 0, -110);

    // Value X
    label_value_accel_x =lv_label_create(bar_accel_x);
    lv_obj_set_style_text_color(label_value_accel_x, lv_color_black(), 0);
    lv_obj_center(label_value_accel_x);
    lv_obj_set_style_text_font(label_value_accel_x, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);


    // Label Y -----------------------------------
    label_accel_y = lv_label_create(lv_scr_act());
    lv_label_set_text(label_accel_y, "ACELERACION Y");
    lv_obj_align(label_accel_y, LV_ALIGN_CENTER, 0, -80);
    lv_obj_set_style_text_font(label_accel_y, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);


    // Bar Y
    bar_accel_y = lv_bar_create(lv_scr_act());
    lv_obj_set_size(bar_accel_y, 150, 25);
    lv_obj_align(bar_accel_y, LV_ALIGN_CENTER, 0, -60);
    lv_bar_set_range(bar_accel_y, -0.1, 0.1);

    // Value Y
    label_value_accel_y =lv_label_create(bar_accel_y);
    lv_obj_set_style_text_color(label_value_accel_y, lv_color_black(), 0);
    lv_obj_center(label_value_accel_y);
    lv_obj_set_style_text_font(label_value_accel_y, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);


    // Label Z------------------------------------
    label_accel_z = lv_label_create(lv_scr_act());
    lv_label_set_text(label_accel_z, "ACELERACION Z");
    lv_obj_align(label_accel_z, LV_ALIGN_CENTER, 0, -30);
    lv_obj_set_style_text_font(label_accel_z, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);


    // Bar Z
    bar_accel_z = lv_bar_create(lv_scr_act());
    lv_obj_set_size(bar_accel_z, 150, 25);
    lv_obj_align(bar_accel_z, LV_ALIGN_CENTER, 0, -10);
    lv_bar_set_range(bar_accel_x, -0.1, 0.1);

    // Value Z
    label_value_accel_z =lv_label_create(bar_accel_z);
    lv_obj_set_style_text_color(label_value_accel_z, lv_color_black(), 0);
    lv_obj_center(label_value_accel_z);
    lv_obj_set_style_text_font(label_value_accel_z, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);


    // Botón Reset ------------------------------------
    lv_obj_t * btn_reset = lv_btn_create(lv_scr_act());
    lv_obj_add_event_cb(btn_reset, reset_event_handler, LV_EVENT_ALL, NULL);
    lv_obj_align(btn_reset, LV_ALIGN_CENTER, 0, 100);
    lv_obj_set_size(btn_reset, 150, 50);
    

    btn_label_reset =lv_label_create(btn_reset);
    lv_label_set_text(btn_label_reset, "RESET");
    lv_obj_set_style_text_color(btn_label_reset, lv_color_white(), 0);
    lv_obj_center(btn_label_reset);
    lv_obj_set_style_text_font(btn_label_reset, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);


    // Botón Calibrar ------------------------------------
    lv_obj_t * btn_calibrartion = lv_btn_create(lv_scr_act());
    lv_obj_add_event_cb(btn_calibrartion, cal_event_handler, LV_EVENT_ALL, NULL);
    lv_obj_align(btn_calibrartion, LV_ALIGN_CENTER, 0, 40);
    lv_obj_set_size(btn_calibrartion, 150, 50);

    lv_obj_set_style_bg_color(btn_calibrartion, lv_color_hex(0x0A2F53), LV_PART_MAIN | LV_STATE_DEFAULT);

    btn_label_calibration =lv_label_create(btn_calibrartion);
    lv_label_set_text(btn_label_calibration, "CALIBRAR");
    lv_obj_set_style_text_color(btn_label_calibration, lv_color_white(), 0);
    lv_obj_center(btn_label_calibration);
    lv_obj_set_style_text_font(btn_label_calibration, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);


    lvgl_qmi8658_ui_init(lv_scr_act());
}

// ------------------------------------
/* void setup()*/
// ------------------------------------
void setup() {
    Serial.begin(115200);
    
    // Inicializa todo el hardware y LVGL con una sola línea
    setup_lvgl_port();

    // Inicializar IMU
    IMU.init(calib, IMU_ADDRESS);

    // Llama a tu función de interfaz
    IMU_LVGL();

}
// ------------------------------------
/* Void loop()*/
// ------------------------------------
void loop() {
    // Mantén esto limpio, LVGL gestiona el resto
    lv_timer_handler();
    delay(5);
}

lv_timer_t *qmi8658_timer = NULL;

static void qmi8658_callback(lv_timer_t *timer) {
  char str_buffer[20];
  IMU.update();
  
  IMU.getAccel(&accelData);
  lv_bar_set_value(bar_accel_x, (int)(accelData.accelX*1000), LV_ANIM_ON);
  snprintf(str_buffer, sizeof(str_buffer), "%.2f", accelData.accelX);
  lv_label_set_text_fmt(label_value_accel_x,"%s m/s2", str_buffer);
  min_x = min(min_x, accelData.accelX);
  max_x = max(max_x, accelData.accelX);
  lv_bar_set_range(bar_accel_x, min_x*1000, max_x*1000);

  lv_bar_set_value(bar_accel_y, (int)(accelData.accelY*1000), LV_ANIM_ON);
  snprintf(str_buffer, sizeof(str_buffer), "%.2f", accelData.accelY);
  lv_label_set_text_fmt(label_value_accel_y,"%s m/s2", str_buffer);
  min_y = min(min_y, accelData.accelY);
  max_y = max(max_y, accelData.accelY);
  lv_bar_set_range(bar_accel_y, min_y*1000, max_y*1000);

  lv_bar_set_value(bar_accel_z, (int)(accelData.accelZ*1000), LV_ANIM_ON);
  snprintf(str_buffer, sizeof(str_buffer), "%.2f", accelData.accelZ);
  lv_label_set_text_fmt(label_value_accel_z,"%s m/s2", str_buffer);
  min_z = min(min_z, accelData.accelZ);
  max_z = max(max_z, accelData.accelZ);
  lv_bar_set_range(bar_accel_z, min_z*1000, max_z*1000);

  IMU.getGyro(&gyroData);
  
  if (IMU.hasTemperature()) {
    //snprintf(str_buffer, sizeof(str_buffer), "%.2fC", IMU.getTemp());
  }
}

void lvgl_qmi8658_ui_init(lv_obj_t *parent) {
  qmi8658_timer = lv_timer_create(qmi8658_callback, 100, NULL);
}

static void reset_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *btn_reset = lv_event_get_target(e);
    if(code == LV_EVENT_CLICKED) {
        min_x = 0; 
        max_x = 0;
        min_y = 0;
        max_y = 0; 
        min_z = 0;
        max_z = 0;
    }
}

static void cal_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *btn_reset = lv_event_get_target(e);
    if(code == LV_EVENT_CLICKED) {
        delay(1000);
        IMU.init(calib, IMU_ADDRESS);
    }
}