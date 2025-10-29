#pragma once

#include "core.hpp"
#include "glad.h"
#include "extern/glm/glm.hpp"
#include <SDL2/SDL.h>
#include "extern/glm/gtc/type_ptr.hpp"


uint loadTexture(const std::string& path);

struct Color{
	uint8_t r,g,b,a;
	Color(){r=0;g=0;b=0;a=255;};
	//Color(uint8_t color){r=color;g=color;b=color;a=255;};
	Color(uint8_t R,uint8_t G,uint8_t B){r=R;g=G;b=B;a=255;};
	Color(uint8_t R,uint8_t G,uint8_t B,uint8_t A){r=R;g=G;b=B;a=A;};
	Color(uint32_t color){//ARGB
		r = (color>>16&0xFF);
		g = (color>>8)&0xFF;
		b = (color)&0xFF;
		a = (color>>24)&0xFF;
	};
	glm::vec4 glColor(){return glm::vec4((float)r/255.0f,(float)g/255.0f,(float)b/255.0f,(float)a/255.0f);}
};



class Graphics : public Module{
	public:
		Graphics();
		~Graphics();
		
		void display();
		void clear(uint32_t color = 0x00000000);
		
		void drawTri(glm::vec3 posA,glm::vec3 posB,glm::vec3 posC,glm::mat4 model,glm::vec2 txA,glm::vec2 txB,glm::vec2 txC,Color colorA,Color colorB,Color colorC);
		void drawRect(glm::vec2 size,glm::mat4 model,glm::vec2 texturePos,glm::vec2 textureSize,Color colorA,Color colorB,Color colorC,Color colorD);
		
		
		
		bool setup() override;
		//bool cleanup() override;
		//void update(float timeStep) override;
		
	private:
		SDL_GLContext glContext;
		SDL_Window* m_window;
		uint shaderProgram=0;
		glm::mat4 viewProjection = glm::mat4(1.0f);
		uint VAO=0,VBO=0;
		
		
		
const std::string vertexShader = R"(
#version 330
layout (location = 0) in vec3 pos;
layout (location = 1) in vec4 color;
layout (location = 2) in vec2 textureCords;

out vec4 fragColor;
out vec2 txCords;

uniform mat4 viewProjection;
uniform mat4 model;

void main(){
	gl_Position = viewProjection * model * vec4(pos,1.0);
	fragColor = color;
	txCords = textureCords;
})";
const std::string fragmentShader = R"(
#version 330
in vec4 fragColor;
in vec2 txCords;

out vec4 FragColor;

uniform sampler2D TX;

void main(){
	FragColor = texture(TX, txCords) * fragColor;
})";
};














int compileShaders(const char* vert, const char* frag);





















