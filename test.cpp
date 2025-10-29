// 2 cpp START
//
//>mk-obj "src/graphics.cpp"
//
//args = "test.cpp -lSDL2 src/graphics.o src/glad.o"
//mk-exe args "test"
//END

#include "core.hpp"
#include "graphics.h"
#include <iostream>



void CORE_log(const std::string& message){
	std::cout<<message<<std::endl;
}


int main(){
	
	Graphics window;
	
	window.setup();
	
	int tx = loadTexture("tea-sip.png");
	glBindTexture(GL_TEXTURE_2D,tx);
	
	while(1){
		
		window.clear(0x444444);
		glBindTexture(GL_TEXTURE_2D,tx);
		window.drawTri(glm::vec3(-0.5f, -0.5f, 0.1f),glm::vec3(0.5f, -0.5f, 0.1f),glm::vec3(0.0f,  0.5f, 0.1f),glm::mat4(1.0f),glm::vec2(1,0),glm::vec2(0,0),glm::vec2(0.5,1),0xFF0000FF,0xFF00FF00,0xFFFF0000);
		window.drawRect(glm::vec2(1,1),glm::mat4(1.0f),glm::vec2(0,0),glm::vec2(1),0xFFFF0000,0xFF00FF00,0xFF0000FF,0xFFFFFF00);
		window.display();
		
		SDL_Delay(16);
	}
	
	
	
	
	
	
	return 0;
}



































