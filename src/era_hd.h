#pragma once
#include <cstdint>

// Game thread only. Keep the pack fixed for the lifetime of the sprite and terrain caches.
void era_init();
bool era_loaded();
bool era_failed();
struct EraFrame {
	const char* name;
	int group, frame, width, height;
	bool tints = false; // the game may have changed its colours (a stack turned to stone, a clone): then they stay

	// x,y locate the cropped destination in the original DEF canvas.
	void paint(uint32_t* dst, int x, int y, int w, int h, int stride,
		const uint8_t* indices = nullptr, int indexStride = 0, bool terrain = false) const;
};
