#version 410 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in uint aFaceId;
layout (location = 3) in vec3 aNormal;

flat out uint faceId;
flat out vec3 faceNormal;
out vec2 texCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
	gl_Position = projection * view * model * vec4(aPos, 1.0f);
	faceId = aFaceId;
	faceNormal = normalize(mat3(transpose(inverse(model))) * aNormal);
	texCoord = aTexCoord;
}
