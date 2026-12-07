#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<stb/stb_image.h>

#include"shaderClass.h"
#include"VBO.h"
#include"VAO.h"
#include"EBO.h"




int main() {
	//Initialize GLFW
	glfwInit();

	//Set GLFW version to 3.3
	//tell GLFW we want to use OpenGL 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//tell GLFW we want to use the core profile
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	GLfloat vertices[] = {
		// Position                 // Color
		-0.5f, -0.5f , 0.0f,  1.0f, 0.0f, 0.0f, 

		 -0.5f, +0.5f , 0.0f,  1.0f, 0.0f, 0.0f, 

		 0.5f,  0.5f , 0.0f,  1.0f, 0.0f, 0.0f,  

		 0.5f , -0.5f,  0.0f, 0.0f, 1.0f,

	};

	GLuint indices[] = {
		0, 1, 2, // first triangle
		0, 2, 3  // second triangle
	};


	//create a window of size 800x800 with title "LearnOpenGL"
	GLFWwindow* window = glfwCreateWindow(800, 800, "LearnOpenGL", NULL, NULL);
	if(window == NULL){
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	//make the context of the window the main context on the current thread
	glfwMakeContextCurrent(window);
	//load all OpenGL function pointers using glad
	gladLoadGL();

	//set the viewport to the size of the window
	glViewport(0, 0, 800, 800);





	


	// Generates Shader object using shaders defualt.vert and default.frag
	Shader shaderProgram("default.vert", "default.frag");



	// Generates Vertex Array Object and binds it
	VAO VAO1;
	VAO1.Bind();

	// Generates Vertex Buffer Object and links it to vertices
	VBO VBO1(vertices, sizeof(vertices));
	// Generates Element Buffer Object and links it to indices
	EBO EBO1(indices, sizeof(indices));

	// Each vertex contains three position floats followed by three color floats.
	// Position attribute
	VAO1.LinkAttrib(
		VBO1,
		0,
		3,
		GL_FLOAT,
		6 * sizeof(float),
		(void*)0
	);

	// Color attribute
	VAO1.LinkAttrib(
		VBO1,
		1,
		3,
		GL_FLOAT,
		6 * sizeof(float),
		(void*)(3 * sizeof(float))
	);
	// Unbind all to prevent accidentally modifying them
	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();


	GLuint uniID = glGetUniformLocation(shaderProgram.ID, "scale");

	//main loop
	while (!glfwWindowShouldClose(window)) {
		//set the clear color to a dark blue
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		shaderProgram.Activate();
		glUniform1f(uniID, 0.5f);
		VAO1.Bind();
		//draw the triangle
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glfwSwapBuffers(window);
		//take care of all events
		glfwPollEvents();
	}

	VAO1.Delete();
	VBO1.Delete();
	EBO1.Delete();
	shaderProgram.Delete();

	//clean up and exit
	glfwDestroyWindow(window);
	glfwTerminate();
	
	return 0; 
}