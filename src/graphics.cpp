#include "../graphics.h"
#define STB_IMAGE_IMPLEMENTATION
#include "../extern/stb_image.h"



uint loadTexture(const std::string& path){
	int width, height, channels;
	uint textureID = 0;
	
	stbi_set_flip_vertically_on_load(1);
	unsigned char* pixels = stbi_load(path.c_str(),&width,&height,&channels,0);
	
	
	if(pixels){
		GLenum dataFormat = GL_RGB;
		
		if(channels == 4){
			dataFormat = GL_RGBA;
		}else if(channels == 3){
			dataFormat = GL_RGB;
		}else{
			CORE_log("[loadTexture] unsupported channel count: "+std::to_string(channels)+" for: "+path);
			stbi_image_free(pixels);
			return 0;
		}
		
		glGenTextures(1,&textureID);
		glBindTexture(GL_TEXTURE_2D,textureID);
		
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexImage2D(GL_TEXTURE_2D,0,dataFormat,width,height,0,dataFormat,GL_UNSIGNED_BYTE,pixels);
		
		stbi_image_free(pixels);
	}else{
		CORE_log("[loadTexture] failed to load texture: "+path+".  Reason: "+stbi_failure_reason());
	}
	
	
	return textureID;
}










int compileShaders(const char* vert, const char* frag){
	uint vertex,fragment,program;
	
	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex,1,&vert,NULL);
	glCompileShader(vertex);
	
	int success=0;
	char info[1024];
	glGetShaderiv(vertex,GL_COMPILE_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(vertex,1024,NULL,info);
		CORE_log(std::string(info));
		return -1;
	}
	
	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment,1,&frag,NULL);
	glCompileShader(fragment);
	
	glGetShaderiv(fragment,GL_COMPILE_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(fragment,1024,NULL,info);
		CORE_log(std::string(info));
		glDeleteShader(vertex);
		return -1;
	}
	
	program = glCreateProgram();
	glAttachShader(program,vertex);
	glAttachShader(program,fragment);
	glLinkProgram(program);
	
	glDeleteShader(vertex);
	glDeleteShader(fragment);
	
	glGetProgramiv(program,GL_LINK_STATUS,&success);
	if(!success){
		glGetProgramInfoLog(fragment,1024,NULL,info);
		CORE_log(std::string(info));
		return -1;
	}
	
	return program;
}



void Graphics::drawTri(glm::vec3 posA,glm::vec3 posB,glm::vec3 posC,glm::mat4 model,glm::vec2 txA,glm::vec2 txB,glm::vec2 txC,Color colorA,Color colorB,Color colorC){
	
	std::vector<float> vertices;
	
	vertices.push_back(posA.x);
	vertices.push_back(posA.y);
	vertices.push_back(posA.z);
	vertices.push_back(colorA.glColor().x);
	vertices.push_back(colorA.glColor().y);
	vertices.push_back(colorA.glColor().z);
	vertices.push_back(colorA.glColor().w);
	vertices.push_back(txA.x);
	vertices.push_back(txA.y);
	
	vertices.push_back(posB.x);
	vertices.push_back(posB.y);
	vertices.push_back(posB.z);
	vertices.push_back(colorB.glColor().x);
	vertices.push_back(colorB.glColor().y);
	vertices.push_back(colorB.glColor().z);
	vertices.push_back(colorB.glColor().w);
	vertices.push_back(txB.x);
	vertices.push_back(txB.y);
	
	vertices.push_back(posC.x);
	vertices.push_back(posC.y);
	vertices.push_back(posC.z);
	vertices.push_back(colorC.glColor().x);
	vertices.push_back(colorC.glColor().y);
	vertices.push_back(colorC.glColor().z);
	vertices.push_back(colorC.glColor().w);
	vertices.push_back(txC.x);
	vertices.push_back(txC.y);
	
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
	
	glUseProgram(shaderProgram);
	
	static int modelLoc = glGetUniformLocation(shaderProgram, "model");
	static int viewProjectionLoc = glGetUniformLocation(shaderProgram, "viewProjection");
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
	glUniformMatrix4fv(viewProjectionLoc, 1, GL_FALSE, glm::value_ptr(viewProjection));
	
	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLES, 0, 3);
	
}
void Graphics::drawRect(glm::vec2 size,glm::mat4 model,glm::vec2 texturePos,glm::vec2 textureSize,Color colorA,Color colorB,Color colorC,Color colorD){
	glm::vec2 sizeh = size/2.0f;
	
	glm::vec3 pos1 = glm::vec3(-sizeh.x,sizeh.y,0.0f);
	glm::vec3 pos2 = glm::vec3(-sizeh.x,-sizeh.y,0.0f);
	glm::vec3 pos3 = glm::vec3(sizeh.x,sizeh.y,0.0f);
	glm::vec3 pos4 = glm::vec3(sizeh.x,-sizeh.y,0.0f);
	
	
	
	std::vector<float> vertices;
	
	vertices.push_back(pos1.x); vertices.push_back(pos1.y); vertices.push_back(pos1.z);
	vertices.push_back(colorB.glColor().x); vertices.push_back(colorB.glColor().y); vertices.push_back(colorB.glColor().z); vertices.push_back(colorB.glColor().w);
	vertices.push_back(texturePos.x); vertices.push_back(1+-texturePos.y);
	
	vertices.push_back(pos2.x); vertices.push_back(pos2.y); vertices.push_back(pos2.z);
	vertices.push_back(colorC.glColor().x); vertices.push_back(colorC.glColor().y); vertices.push_back(colorC.glColor().z); vertices.push_back(colorC.glColor().w);
	vertices.push_back(texturePos.x); vertices.push_back(1+-(texturePos.y+textureSize.y));
	
	vertices.push_back(pos3.x); vertices.push_back(pos3.y); vertices.push_back(pos3.z);
	vertices.push_back(colorD.glColor().x); vertices.push_back(colorD.glColor().y); vertices.push_back(colorD.glColor().z); vertices.push_back(colorD.glColor().w);
	vertices.push_back(texturePos.x+textureSize.x); vertices.push_back(1+-texturePos.y);
	
	vertices.push_back(pos4.x); vertices.push_back(pos4.y); vertices.push_back(pos4.z);
	vertices.push_back(colorD.glColor().x); vertices.push_back(colorD.glColor().y); vertices.push_back(colorD.glColor().z); vertices.push_back(colorD.glColor().w);
	vertices.push_back(texturePos.x+textureSize.x); vertices.push_back(1+-(texturePos.y+textureSize.y));
	
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
	
	glUseProgram(shaderProgram);
	
	static int modelLoc = glGetUniformLocation(shaderProgram, "model");
	static int viewProjectionLoc = glGetUniformLocation(shaderProgram, "viewProjection");
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
	glUniformMatrix4fv(viewProjectionLoc, 1, GL_FALSE, glm::value_ptr(viewProjection));
	
	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	glBindVertexArray(0);
}




Graphics::Graphics():Module("Graphics"){
	if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0){
		CORE_log("SDL could not initialize! SDL_Error: "+std::string(SDL_GetError()));
		exit(1);
	}
	
	// OpenGL 3.3 Core
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_COMPATIBILITY );
	
	
}
Graphics::~Graphics(){}



void Graphics::display(){
	SDL_GL_SwapWindow(m_window);
}
void Graphics::clear(uint32_t color){
	glClearColor(((color>>16)&0xff)/255.0f,((color>>8)&0xff)/255.0f,(color&0xff)/255.0f,1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}




bool Graphics::setup(){
	
	m_window = SDL_CreateWindow(
		"window",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		800,
		600,
		SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL
	);
	if(m_window == nullptr){
		CORE_log("Window could not be created! SDL_Error: "+std::string(SDL_GetError())+"\n");
		exit(1);
	}
	
	glContext = SDL_GL_CreateContext(m_window);
	if(!glContext){ CORE_log("Failed to create OpenGL context: "+std::string(SDL_GetError())); exit(1); }
	if(!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)){
		CORE_log("Failed to initialize GLAD");
		exit(1);
	}
	SDL_GL_SetSwapInterval(0);// Vsync: disabled
	glViewport(0,0,800,600);
	
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	shaderProgram = compileShaders(vertexShader.c_str(),fragmentShader.c_str());
	
	
	viewProjection = glm::perspective(glm::radians(90.0f), 800.0f / 600.0f, 0.1f, 1000.0f);
	viewProjection *= glm::translate(glm::mat4(1.0f),glm::vec3(0.0f,0.0f,-1.0f));
	
	
	
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(3*sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(7*sizeof(float)));
	glEnableVertexAttribArray(2);
	
	return 1;
}









