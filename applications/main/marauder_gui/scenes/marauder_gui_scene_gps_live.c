#include "../marauder_gui_app_i.h"
#include "../minmea.h"

#include <stdio.h>
#include <string.h>

static void marauder_gui_scene_gps_live_redraw(MarauderGuiApp* app) {
	char line[32];
	widget_reset(app->widget);
	widget_add_string_element(app->widget, 64, 1, AlignCenter, AlignTop, FontPrimary, "GPS Live");

	snprintf(line, sizeof(line), "Lat %.5f", (double)app->gps_latitude);
	widget_add_string_element(app->widget, 2, 14, AlignLeft, AlignTop, FontSecondary, line);
	snprintf(line, sizeof(line), "Lon %.5f", (double)app->gps_longitude);
	widget_add_string_element(app->widget, 2, 24, AlignLeft, AlignTop, FontSecondary, line);
	snprintf(line, sizeof(line), "Alt %.1f%c", (double)app->gps_altitude, app->gps_altitude_units);
	widget_add_string_element(app->widget, 2, 34, AlignLeft, AlignTop, FontSecondary, line);
	snprintf(line, sizeof(line), "Spd %.1fkn  Crs %.1f", (double)app->gps_speed, (double)app->gps_course);
	widget_add_string_element(app->widget, 2, 44, AlignLeft, AlignTop, FontSecondary, line);
	snprintf(
		line,
		sizeof(line),
		"Fix %s  Sat %d",
		app->gps_valid ? "YES" : "NO",
		app->gps_satellites);
	widget_add_string_element(app->widget, 2, 54, AlignLeft, AlignTop, FontSecondary, line);
}

static void marauder_gui_scene_gps_live_parse_line(MarauderGuiApp* app, const char* input) {
	const char* start = strchr(input, '$');
	if(!start) return;

	char sentence[MINMEA_MAX_SENTENCE_LENGTH + 1];
	strncpy(sentence, start, sizeof(sentence) - 1);
	sentence[sizeof(sentence) - 1] = '\0';

	switch(minmea_sentence_id(sentence, false)) {
	case MINMEA_SENTENCE_RMC: {
		struct minmea_sentence_rmc frame;
		if(minmea_parse_rmc(&frame, sentence)) {
			app->gps_valid = frame.valid;
			app->gps_latitude = minmea_tocoord(&frame.latitude);
			app->gps_longitude = minmea_tocoord(&frame.longitude);
			app->gps_speed = minmea_tofloat(&frame.speed);
			app->gps_course = minmea_tofloat(&frame.course);
		}
	} break;
	case MINMEA_SENTENCE_GGA: {
		struct minmea_sentence_gga frame;
		if(minmea_parse_gga(&frame, sentence)) {
			app->gps_latitude = minmea_tocoord(&frame.latitude);
			app->gps_longitude = minmea_tocoord(&frame.longitude);
			app->gps_altitude = minmea_tofloat(&frame.altitude);
			app->gps_altitude_units = frame.altitude_units;
			app->gps_fix_quality = frame.fix_quality;
			app->gps_satellites = frame.satellites_tracked;
			app->gps_valid = frame.fix_quality > 0;
		}
	} break;
	case MINMEA_SENTENCE_GLL: {
		struct minmea_sentence_gll frame;
		if(minmea_parse_gll(&frame, sentence)) {
			app->gps_latitude = minmea_tocoord(&frame.latitude);
			app->gps_longitude = minmea_tocoord(&frame.longitude);
			app->gps_valid = frame.status == MINMEA_GLL_STATUS_DATA_VALID;
		}
	} break;
	default:
		break;
	}

	marauder_gui_scene_gps_live_redraw(app);
}

static void marauder_gui_scene_gps_live_uart_line(MarauderGuiApp* app, const char* line) {
	marauder_gui_scene_gps_live_parse_line(app, line);
}

static void marauder_gui_scene_gps_live_tick(MarauderGuiApp* app) {
	marauder_gui_scene_gps_live_redraw(app);
}

void marauder_gui_scene_gps_live_on_enter(void* context) {
	MarauderGuiApp* app = context;

	app->gps_valid = false;
	app->gps_latitude = 0.0f;
	app->gps_longitude = 0.0f;
	app->gps_altitude = 0.0f;
	app->gps_altitude_units = 'm';
	app->gps_speed = 0.0f;
	app->gps_course = 0.0f;
	app->gps_fix_quality = 0;
	app->gps_satellites = 0;

	app->uart_line_handler = marauder_gui_scene_gps_live_uart_line;
	app->tick_handler = marauder_gui_scene_gps_live_tick;
	view_dispatcher_switch_to_view(app->view_dispatcher, MarauderGuiViewWidget);
	marauder_gui_scene_gps_live_redraw(app);

	marauder_uart_send_line(app->uart, "stopscan");
	marauder_uart_send_line(app->uart, "nmea");
}

bool marauder_gui_scene_gps_live_on_event(void* context, SceneManagerEvent event) {
	UNUSED(context);
	UNUSED(event);
	return false;
}

void marauder_gui_scene_gps_live_on_exit(void* context) {
	MarauderGuiApp* app = context;
	marauder_uart_send_line(app->uart, "stopscan");
	app->uart_line_handler = NULL;
	app->tick_handler = NULL;
	widget_reset(app->widget);
}
