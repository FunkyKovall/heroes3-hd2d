// Settings: h3hd.ini (menu.cpp reads, writes and shows them).
#pragma once
struct Config {
	int on = 1;               // off: the game's own picture
	int vsync = 1;
	float render_scale = 1;   // 3D resolution relative to the window
	float pitch = 53, fov = 36, zoom = 1.15f; // the camera: degrees down, field of view, zoom
	float tall = 1;           // things: 1 as they are drawn
	int smooth = 1;           // moving things and scrolling between two of the game's steps
	float sky = 1;            // the light that isn't the sun's; it goes with the sun: at 0, night
	float sun = 1.4f, sun_elevation = 57, sun_azimuth = 118; // azimuth: clockwise from north
	int shadows = 2;          // sun shadow map: 0 off, 1 2048, 2 4096
	float shadow_strength = 0.62f, shadow_softness = 1.0f;
	float ao = 0.5f, ao_radius = 60, contact = 0.55f;
	float lights = 1.0f, bloom = 0.35f, shafts = 0.35f, haze = 0.35f;
	float exposure = 1.0f, contrast = 1.0f, saturation = 1.06f, dof = 0.5f;
	int taa = 1;
	float sharpen = 0.3f;
	float detail = 1.0f;      // fine structure added to the ground
	float wave_height = 1.1f, foam = 1.0f, water_clarity = 1.0f, mirror = 1.0f;
	float relief = 0.5f;
	float cloud_height = 70, cloud_light = 1, cloud_speed = 1; // over what isn't explored
	int battle = 1;           // battles in 3D
	float battle_pitch = 28, battle_fov = 46, battle_zoom = 1, battle_tall = 1, battle_grass = 1, battle_hexes = 1;
	int town = 1;             // towns in 3D
	float town_sway = 1, town_follow = 1, town_dusk = .7f, town_sun = 0, town_life = 1, town_smoke = 1; // the camera's own movement, and with the mouse; evening on the last days; degrees; birds, snow, dust ..
	int week = 1;             // the sun moves with the day of the week
	int rt = 1, rt_shadows = 1, rt_ao = 1, rt_rays = 2;
	float rt_scale = 0.5f, rt_gi = 1.0f, rt_reflections = 1.0f, rt_ao_radius = 90;
	int dlss = 1;             // 1 DLAA, 2 quality ..
	int dlss5 = 0;            // the neural rendering model on the result (unofficial; the player brings nvngx_dlssnr.dll)
	float nr_strength = 1.17f, nr_colour = 1.0f, nr_guard = 4.872f, nr_intensity = 1.532f, nr_structure = 1.84f, nr_tone = 1.989f;
	int nr_style = 1, nr_preset = 2, nr_scale = 77;
	int debug = 0;
};
extern Config cfg;

struct Opt { const char *key, *label, *help; float lo, hi; int Config::*i; float Config::*f; const char* items; }; // key null: a heading
extern const Opt OPTS[];
extern const int N_OPTS;
void config_load();
void config_save();
bool config_set(const char* key, float v);
