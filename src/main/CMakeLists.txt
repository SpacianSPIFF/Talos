set(srcs
    "main.c"
    "my_platform.c"
    "drive.c"
    "actions.c"
    "controller.c"
)

set(requires "bluepad32" "btstack" "driver" "esp_timer")

idf_component_register(SRCS ${srcs}
                       INCLUDE_DIRS "."
                       REQUIRES ${requires})