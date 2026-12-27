#pragma once
// The first dispatch estimates local displacement in both directions once per pair.
// The second resamples the two premultiplied images at the requested time.
static const char* CREATURE_CS = R"(#version 460 core
layout(local_size_x = 8, local_size_y = 8) in;
layout(binding = 8) uniform sampler2DArray u_atlas;
layout(binding = 10) uniform sampler2DArray u_flow;
layout(rgba16f, binding = 0) writeonly uniform image2D flowOut;
layout(rgba8, binding = 1) writeonly uniform image2D poseOut;
uniform ivec3 src[2]; // atlas x,y,layer
uniform ivec4 crop[2]; // top left in common canvas, width and height
uniform ivec2 size;
uniform int layer;
uniform int rim;
uniform float phase; // zero for motion estimation

vec4 pixel(int i, vec2 p) {
	vec2 q = p - vec2(crop[i].xy);
	// Adventure objects can extend all the way to the crop boundary.
	if (any(lessThan(q, vec2(0))) || any(greaterThanEqual(q, vec2(crop[i].zw)))) return vec4(0);
	q = clamp(q, vec2(0.5), vec2(crop[i].zw) - 0.5);
	return textureLod(u_atlas, vec3((vec2(src[i].xy) + q) / 4096.0, src[i].z), 0.0);
}
vec2 motion(int i, vec2 p) {
	vec4 block[25];
	for (int k = 0; k < 25; ++k)
		block[k] = pixel(i, p + vec2(k % 5 - 2, k / 5 - 2) * 2.0);
	vec2 best = vec2(0.0);
	float error = 1e5;
	for (int stride = 4; stride > 0; stride /= 2) {
		vec2 center = best;
		for (int j = 0; j < 9; ++j) {
			vec2 d = center + vec2(j % 3 - 1, j / 3 - 1) * float(stride);
			float cost = dot(d, d) * 0.014;
			for (int k = 0; k < 25; ++k) {
				vec2 q = p + d + vec2(k % 5 - 2, k / 5 - 2) * 2.0;
				cost += dot(abs(block[k] - pixel(1 - i, q)), vec4(0.3, 0.55, 0.15, 0.7));
			}
			if (cost < error) { error = cost; best = d; }
		}
		if (error < 0.001) break;
	}
	return best;
}
void main() {
	ivec2 id = ivec2(gl_GlobalInvocationID.xy);
	ivec2 tiles = (size + 7) / 8;
	if (phase == 0.0) {
		if (any(greaterThanEqual(id, tiles))) return;
		vec2 p = vec2(id * 8) + 4.0;
		imageStore(flowOut, id, vec4(motion(0, p), motion(1, p)));
		return;
	}
	if (any(greaterThanEqual(id, size + 8))) return;
	vec2 p = vec2(id - 4) + 0.5;
	vec4 c = vec4(0.0);
	if (all(greaterThanEqual(p, vec2(rim))) && all(lessThan(p, vec2(size) - float(rim)))) {
		vec2 uv = clamp(p / 8.0, vec2(0.5), vec2(tiles) - 0.5) / vec2(textureSize(u_flow, 0).xy);
		vec4 v = textureLod(u_flow, vec3(uv, layer), 0.0);
		// Prefer the nearer pose where forward and backward estimates disagree.
		float mismatch = smoothstep(1.0, 6.0, length(v.xy + v.zw));
		vec2 d = mix(v.xy, -v.zw, phase);
		float t = mix(phase, smoothstep(0.15, 0.85, phase), mismatch);
		c = mix(pixel(0, p - phase * d), pixel(1, p + (1.0 - phase) * d), t);
	}
	imageStore(poseOut, id, c);
}
)";
