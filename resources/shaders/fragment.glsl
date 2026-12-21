#version 410 core
out vec4 fragColor;

flat in uint faceId;
in vec2 texCoord;

uniform sampler2D ourTexture;
uniform float textureMix;

const int FACE_COLOR_COUNT = 6;
const vec3 FACE_COLORS[FACE_COLOR_COUNT] = vec3[FACE_COLOR_COUNT](
	vec3(0.90, 0.25, 0.25),
	vec3(0.95, 0.55, 0.18),
	vec3(0.90, 0.80, 0.20),
	vec3(0.25, 0.75, 0.35),
	vec3(0.25, 0.50, 0.90),
	vec3(0.70, 0.30, 0.85)
);

vec3 faceColor(uint id) {
	return FACE_COLORS[int(id % uint(FACE_COLOR_COUNT))];
}

void main() {
	vec4 color = vec4(faceColor(faceId), 1.0);
	vec4 textureColor = texture(ourTexture, texCoord);
	fragColor = mix(color, textureColor, clamp(textureMix, 0.0, 1.0));
}
