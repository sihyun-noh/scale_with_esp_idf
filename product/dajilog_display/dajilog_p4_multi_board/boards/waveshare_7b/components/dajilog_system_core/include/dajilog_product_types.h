#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DAJILOG_MOTOR_CHANNEL_COUNT 4U
#define DAJILOG_RECIPE_NAME_CAPACITY 32U
#define DAJILOG_ALARM_TEXT_CAPACITY 64U
#define DAJILOG_SETTING_ZONE_COUNT 2U
#define DAJILOG_SETTING_NAME_CAPACITY 40U
#define DAJILOG_PRODUCT_ID_CAPACITY 40U
#define DAJILOG_LOT_ID_CAPACITY 32U
#define DAJILOG_RIDGE_PROFILE_LIMIT 8U
#define DAJILOG_PRODUCT_CATALOG_LIMIT 8U
#define DAJILOG_PRODUCT_NAME_CAPACITY 64U

/** @brief RUN 사전 점검의 고정 표시 순서. */
typedef enum {
    DAJILOG_RUN_CHECK_OPERATION = 0,
    DAJILOG_RUN_CHECK_MOTOR_A,
    DAJILOG_RUN_CHECK_MOTOR_B,
    DAJILOG_RUN_CHECK_MOTOR_C,
    DAJILOG_RUN_CHECK_MOTOR_D,
    DAJILOG_RUN_CHECK_SPEED,
    DAJILOG_RUN_CHECK_APPLIED,
    DAJILOG_RUN_CHECK_PRODUCT,
    DAJILOG_RUN_CHECK_TABLE_A,
    DAJILOG_RUN_CHECK_TABLE_B,
    DAJILOG_RUN_CHECK_TABLE_C,
    DAJILOG_RUN_CHECK_TABLE_D,
    DAJILOG_RUN_CHECK_FAULT,
    DAJILOG_RUN_CHECK_COUNT,
} dajilog_run_check_id_t;

typedef enum {
    DAJILOG_RUN_CHECK_PENDING = 0,
    DAJILOG_RUN_CHECK_PASS = 1,
    DAJILOG_RUN_CHECK_FAIL = 2,
    DAJILOG_RUN_CHECK_NOT_APPLICABLE = 3,
} dajilog_run_check_state_t;

typedef struct {
    dajilog_run_check_state_t state;
    char reason[64];
} dajilog_run_check_item_t;

typedef struct {
    bool all_ready;
    bool auto_mode;
    bool waiting_for_motion;
    uint8_t driver_modes[2];
    int64_t checked_at_us;
    dajilog_run_check_item_t items[DAJILOG_RUN_CHECK_COUNT];
} dajilog_run_readiness_t;

typedef struct {
    char code[DAJILOG_PRODUCT_ID_CAPACITY];
    char name[DAJILOG_PRODUCT_NAME_CAPACITY];
    char lot[DAJILOG_LOT_ID_CAPACITY];
    float nitrogen_percent;
    bool enabled;
} dajilog_product_entry_t;

typedef struct {
    uint32_t count;
    dajilog_product_entry_t products[DAJILOG_PRODUCT_CATALOG_LIMIT];
} dajilog_product_catalog_t;

typedef enum {
    DAJILOG_SETTING_ZONE_SURFACE = 0,
    DAJILOG_SETTING_ZONE_SUBSURFACE = 1,
} dajilog_setting_zone_id_t;

/** @brief Persistent product input; calculated output is never stored here. */
typedef struct {
    char name[DAJILOG_SETTING_NAME_CAPACITY];
    char product[DAJILOG_PRODUCT_ID_CAPACITY];
    char lot[DAJILOG_LOT_ID_CAPACITY];
    float rate_kg_per_10a;
    float reference_speed_kmh;
    uint16_t first_channel_permille;
    bool configured;
} dajilog_zone_settings_t;

typedef enum {
    DAJILOG_SETTING_UNSET = 0,
    DAJILOG_SETTING_CONFIGURED,
    DAJILOG_SETTING_CONFIRMED,
} dajilog_setting_readiness_t;

typedef enum {
    DAJILOG_WORK_WIDTH_RIDGE_ONLY = 0,
    DAJILOG_WORK_WIDTH_RIDGE_AND_FURROW,
} dajilog_work_width_mode_t;

typedef enum {
    DAJILOG_PRESCRIPTION_BY_NITROGEN = 0,
    DAJILOG_PRESCRIPTION_BY_PRODUCT_AMOUNT,
} dajilog_prescription_input_mode_t;

enum {
    DAJILOG_RIDGE_PRESENT_COUNT = 1U << 0,
    DAJILOG_RIDGE_PRESENT_WIDTH = 1U << 1,
    DAJILOG_RIDGE_PRESENT_FURROW_WIDTH = 1U << 2,
    DAJILOG_RIDGE_PRESENT_SECTION_LENGTH = 1U << 3,
    DAJILOG_RIDGE_PRESENT_WORK_WIDTH_MODE = 1U << 4,
};

#define DAJILOG_RIDGE_REQUIRED_MASK                                         \
    (DAJILOG_RIDGE_PRESENT_COUNT | DAJILOG_RIDGE_PRESENT_WIDTH |           \
     DAJILOG_RIDGE_PRESENT_SECTION_LENGTH |                                \
     DAJILOG_RIDGE_PRESENT_WORK_WIDTH_MODE)

enum {
    DAJILOG_PRESCRIPTION_PRESENT_INPUT_MODE = 1U << 0,
    DAJILOG_PRESCRIPTION_PRESENT_NITROGEN_TARGET = 1U << 1,
    DAJILOG_PRESCRIPTION_PRESENT_SURFACE_RATIO = 1U << 2,
    DAJILOG_PRESCRIPTION_PRESENT_SURFACE_N_PCT = 1U << 3,
    DAJILOG_PRESCRIPTION_PRESENT_SUBSURFACE_N_PCT = 1U << 4,
    DAJILOG_PRESCRIPTION_PRESENT_SURFACE_PRODUCT = 1U << 5,
    DAJILOG_PRESCRIPTION_PRESENT_SUBSURFACE_PRODUCT = 1U << 6,
    DAJILOG_PRESCRIPTION_PRESENT_MANUAL_SURFACE = 1U << 7,
    DAJILOG_PRESCRIPTION_PRESENT_MANUAL_SUBSURFACE = 1U << 8,
};

typedef struct {
    uint32_t presence_mask;
    uint32_t ridge_count;
    float ridge_width_m;
    float actual_length_m;
    float included_furrow_width_m;
    dajilog_work_width_mode_t work_width_mode;
} dajilog_ridge_settings_t;

/** @brief One independent ridge entered by the 7B screen; no NVS pointers. */
typedef struct {
    float width_m;
    float furrow_width_m;
    float whole_length_m;
    float north_length_m;
    float south_length_m;
    uint8_t work_width_mode;
    uint8_t split_section;
    uint8_t reserved[2];
} dajilog_ridge_profile_input_t;

/** @brief Change only the width of one registered Bxx draft. */
typedef struct {
    uint32_t id;
    float width_m;
} dajilog_ridge_profile_edit_t;

typedef struct {
    uint32_t id;
    dajilog_ridge_profile_input_t input;
} dajilog_ridge_profile_t;

typedef struct {
    uint32_t count;
    uint32_t selected_id;
    dajilog_ridge_profile_t profiles[DAJILOG_RIDGE_PROFILE_LIMIT];
    uint32_t next_id;
} dajilog_ridge_profiles_snapshot_t;

typedef struct {
    uint32_t presence_mask;
    dajilog_prescription_input_mode_t input_mode;
    float nitrogen_rate_kg_n_per_10a;
    float surface_nitrogen_ratio_pct;
    float surface_fertilizer_nitrogen_pct;
    float subsurface_fertilizer_nitrogen_pct;
    float surface_product_rate_kg_per_10a;
    float subsurface_product_rate_kg_per_10a;
    float manual_surface_rate_kg_min;
    float manual_subsurface_rate_kg_min;
} dajilog_prescription_settings_t;

#define DAJILOG_CALIBRATION_BINDING_ID_SIZE 40U
typedef struct {
    char table_id[DAJILOG_CALIBRATION_BINDING_ID_SIZE];
    uint32_t revision;
    uint32_t content_hash;
} dajilog_calibration_binding_t;

typedef struct {
    dajilog_ridge_settings_t ridge;
    dajilog_prescription_settings_t prescription;
    char selected_product_codes[DAJILOG_SETTING_ZONE_COUNT][DAJILOG_PRODUCT_ID_CAPACITY];
    dajilog_zone_settings_t zones[DAJILOG_SETTING_ZONE_COUNT];
    dajilog_calibration_binding_t calibration[DAJILOG_MOTOR_CHANNEL_COUNT];
    uint32_t ridge_revision;
    uint32_t prescription_revision;
    dajilog_setting_readiness_t draft_readiness;
    dajilog_setting_readiness_t saved_readiness;
    uint32_t saved_revision;
    uint32_t applied_revision;
    bool dirty;
} dajilog_product_settings_snapshot_t;

/** @brief D-013 수동 시비 목표. AUTO 처방과 독립적으로 저장한다. */
typedef struct {
    char product_codes[DAJILOG_SETTING_ZONE_COUNT][DAJILOG_PRODUCT_ID_CAPACITY];
    float target_kg_min[DAJILOG_SETTING_ZONE_COUNT]; /* 전층 A+B, 지중 C+D 합계 */
    uint32_t saved_revision;
    uint32_t applied_revision;
    bool dirty;
} dajilog_manual_target_snapshot_t;

typedef enum {
    DAJILOG_OPERATION_BOOT = 0,
    DAJILOG_OPERATION_INITIALIZING,
    DAJILOG_OPERATION_READY,
    DAJILOG_OPERATION_RUN_AUTO,
    DAJILOG_OPERATION_RUN_MANUAL,
    DAJILOG_OPERATION_STOPPING,
    DAJILOG_OPERATION_FAULT,
    DAJILOG_OPERATION_WAIT_AUTO,
    DAJILOG_OPERATION_WAIT_MANUAL,
} dajilog_operation_state_t;

typedef enum {
    DAJILOG_WORK_MODE_AUTO = 0,
    DAJILOG_WORK_MODE_MANUAL,
    DAJILOG_WORK_MODE_TEST,
} dajilog_work_mode_t;

typedef enum {
    DAJILOG_MOTOR_DISABLED = 0,
    DAJILOG_MOTOR_OFFLINE,
    DAJILOG_MOTOR_READY,
    DAJILOG_MOTOR_RUNNING,
    DAJILOG_MOTOR_STOPPING,
    DAJILOG_MOTOR_FAULT,
} dajilog_motor_state_t;

typedef enum {
    DAJILOG_ALARM_NONE = 0,
    DAJILOG_ALARM_INFO,
    DAJILOG_ALARM_WARNING,
    DAJILOG_ALARM_CRITICAL,
} dajilog_alarm_severity_t;

typedef struct {
    float speed_kmh;
    float target_speed_kmh;
    uint32_t signal_age_ms;
    bool online;
    bool reverse; /* TR07E direction bit; never infer direction from speed magnitude. */
    bool simulated; /* Clearly distinguish bench speed from a real TR07E frame. */
} dajilog_vehicle_snapshot_t;

typedef struct {
    uint32_t actual_rpm;
    uint32_t target_rpm;
    uint32_t driver_status;
    float target_kg_min;
    float load_pct;
    float output_voltage;
    uint16_t command_decivolt;
    uint16_t command_readback_decivolt;
    uint16_t measured_decivolt;
    bool command_pending;
    bool command_readback_valid;
    bool measured_voltage_valid;
    int64_t measured_timestamp_us;
    int64_t status_timestamp_us;
    int64_t fault_timestamp_us;
    int64_t readback_timestamp_us;
    float output_current;
    float temperature_c;
    uint32_t error_code;
    dajilog_motor_state_t state;
    bool enabled;
    bool online;
} dajilog_motor_snapshot_t;

enum {
    DAJILOG_MOTOR_OUTPUT_STEP_MAX = 24U,
    DAJILOG_MOTOR_DECIVOLT_PER_STEP = 5U,
    DAJILOG_MOTOR_OUTPUT_DECIVOLT_MAX = 120U,
};

typedef struct {
    uint8_t motor_index;
    uint8_t output_step;
    int8_t trim_decivolt;
    uint16_t final_decivolt;
} dajilog_motor_voltage_command_t;

/** @brief Applied driver configuration; editing and service tests never mutate it. */
typedef struct {
    uint8_t driver_index;
    uint8_t mode; /* 0: disabled, 1: auto (not implemented), 2: manual */
    uint8_t step[2];
    uint8_t fine_decivolt[2];
    uint32_t revision;
} dajilog_driver_setting_t;

typedef struct {
    uint32_t revision;
    int64_t timestamp_us;
    dajilog_operation_state_t operation_state;
    dajilog_work_mode_t work_mode;
    bool can_online;
    dajilog_vehicle_snapshot_t vehicle;
    dajilog_motor_snapshot_t motors[DAJILOG_MOTOR_CHANNEL_COUNT];
    float estimated_kg_min[2]; /* S1/S2: selected table + fresh 0x7A, not measured mass. */
    float estimated_accum_kg[2]; /* RAM value preserved across STOP/RUN until reset. */
    bool estimate_valid[2];
    bool estimate_has_value[2];
    bool estimate_manual; /* 누적값의 출처. 운전 방식 선택과 별도로 유지한다. */
    dajilog_driver_setting_t drivers[2];
    dajilog_alarm_severity_t alarm_severity;
    uint32_t alarm_code;
    char recipe_name[DAJILOG_RECIPE_NAME_CAPACITY];
    char alarm_text[DAJILOG_ALARM_TEXT_CAPACITY];
    uint32_t auto_stop_notice_sequence;
    uint32_t auto_stop_reason_code;
    bool auto_stop_zero_confirmed;
    char auto_stop_reason_text[DAJILOG_ALARM_TEXT_CAPACITY];
} dajilog_dashboard_snapshot_t;

typedef enum {
    DAJILOG_UI_CMD_START_AUTO = 0x07020001U,
    DAJILOG_UI_CMD_START_MANUAL = 0x07020002U,
    DAJILOG_UI_CMD_STOP = 0x07020003U,
    DAJILOG_UI_CMD_ACK_ALARM = 0x07020004U,
    DAJILOG_UI_CMD_SETTINGS_APPLY = 0x07020005U,
    DAJILOG_UI_CMD_SETTINGS_DISCARD = 0x07020006U,
    DAJILOG_UI_CMD_CONFIG_IMPORT = 0x07020007U,
    DAJILOG_UI_CMD_CONFIG_EXPORT = 0x07020008U,
    DAJILOG_UI_CMD_MOTOR_VOLTAGE_TEST = 0x07020009U,
    DAJILOG_UI_CMD_DRIVER_APPLY = 0x0702000AU,
    DAJILOG_UI_CMD_SETTINGS_SAVE = 0x0702000BU,
    DAJILOG_UI_CMD_SETTINGS_CONFIRM = 0x0702000CU,
    DAJILOG_UI_CMD_MANUAL_SAVE = 0x07020030U,
    DAJILOG_UI_CMD_MANUAL_APPLY = 0x07020031U,
    DAJILOG_UI_CMD_MANUAL_DISCARD = 0x07020032U,
    DAJILOG_UI_CMD_RIDGE_ADD = 0x0702000DU,
    DAJILOG_UI_CMD_RIDGE_SELECT = 0x0702000EU,
    DAJILOG_UI_CMD_RIDGE_DELETE = 0x0702000FU,
    DAJILOG_UI_CMD_RIDGE_EDIT = 0x07020010U,
    DAJILOG_UI_CMD_RIDGE_SAVE = 0x07020011U,
    DAJILOG_UI_CMD_ESTIMATE_RESET = 0x07020012U,
} dajilog_ui_command_topic_t;

typedef enum {
    DAJILOG_UI_STATE_DASHBOARD_SNAPSHOT = 0x07021001U,
    DAJILOG_UI_STATE_COMMAND_RESULT = 0x07021002U,
    DAJILOG_UI_STATE_SETTINGS_RESULT = 0x07021003U,
    DAJILOG_UI_STATE_STORAGE_PROGRESS = 0x07021004U,
    DAJILOG_UI_STATE_RIDGE_RESULT = 0x07021005U,
} dajilog_ui_state_topic_t;

#ifdef __cplusplus
}
#endif
