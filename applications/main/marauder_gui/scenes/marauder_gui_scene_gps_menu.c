#include "../marauder_gui_app_i.h"
#include <string.h>

/* The first row is handled locally by the integrated NMEA screen. The remaining rows run a
   Marauder command and show its text output in the shared command scene. */
static const char* const marauder_gps_commands[] = {
    "gps -t", /* Tracker toggle */
    "gps -g fix", /* Fix status */
    "gps -g sat", /* Satellites */
    "gps -g accuracy", /* Accuracy - added in companion v0.7.10 */
    "gps -g text", /* Human-readable location - added in companion v0.7.10 */
    "gps -g nmea", /* One NMEA sentence - added in companion v0.7.10 */
    "nmea", /* Raw NMEA stream */
    "gpspoi -m", /* Mark point of interest */
};

static const MarauderMenuItem marauder_gps_menu_items[] = {
    {"Canli GPS",
     "Live GPS",
     "NMEA akisini parse edip konum ve uydu bilgilerini gosterir.",
     "Parse the NMEA stream and show live position and satellite data."},
    {"Takip",
     "Tracker",
     "GPS takibini ac/kapat. (Eski gpstracker komutu firmware'den kaldirildi.)",
     "Toggle GPS tracking. (The old gpstracker command was dropped from the firmware.)"},
    {"Fix Durumu",
     "Fix Status",
     "GPS'in konum kilidi (fix) durumunu gosterir.",
     "Shows the GPS position lock (fix) status."},
    {"Uydular",
     "Satellites",
     "Gorunen/kullanilan uydu sayisini gosterir.",
     "Shows the number of satellites in view/used."},
    {"Dogruluk",
     "Accuracy",
     "Mevcut konum dogrulugunu gosterir.",
     "Shows the current position accuracy."},
    {"Konum Metni",
     "Location Text",
     "Konumu okunabilir metin olarak gosterir.",
     "Shows the location as human-readable text."},
    {"NMEA Cumlesi",
     "NMEA Sentence",
     "Tek bir NMEA cumlesi gosterir.",
     "Shows a single NMEA sentence."},
    {"NMEA Akisi",
     "NMEA Stream",
     "GPS modulunun ham NMEA cumlelerini akitir.",
     "Streams the raw NMEA sentences from the GPS module."},
    {"POI Isaretle",
     "Mark POI",
     "Mevcut konumu ilgi noktasi (POI) olarak isaretler.",
     "Marks the current location as a point of interest (POI)."},
};

void marauder_gui_scene_gps_menu_on_enter(void* context) {
    MarauderGuiApp* app = context;
    marauder_gui_menu_set_items(
        app,
        marauder_gps_menu_items,
        sizeof(marauder_gps_menu_items) / sizeof(marauder_gps_menu_items[0]),
        "GPS");
}

bool marauder_gui_scene_gps_menu_on_event(void* context, SceneManagerEvent event) {
    MarauderGuiApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        if(event.event == 0) {
            scene_manager_next_scene(app->scene_manager, MarauderGuiSceneGpsLive);
            consumed = true;
        } else {
            size_t command_index = event.event - 1;
            size_t count = sizeof(marauder_gps_commands) / sizeof(marauder_gps_commands[0]);
            if(command_index < count) {
                strncpy(
                    app->terminal_cmd,
                    marauder_gps_commands[command_index],
                    sizeof(app->terminal_cmd) - 1);
                app->terminal_cmd[sizeof(app->terminal_cmd) - 1] = '\0';
                scene_manager_next_scene(app->scene_manager, MarauderGuiSceneCmdOutput);
                consumed = true;
            }
        }
    }

    return consumed;
}

void marauder_gui_scene_gps_menu_on_exit(void* context) {
    MarauderGuiApp* app = context;
    app->tick_handler = NULL;
}
