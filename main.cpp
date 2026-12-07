#include<iostream>
#include<vector>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<stb/stb_image.h>
#include <cmath>
#include <filesystem>
#include <string>
using namespace std;

#include"Texture.h"
#include"shaderClass.h"
#include"VBO.h"
#include"VAO.h"
#include"EBO.h"
#include "Spline.h"




int main() {

	float width;

	cout << "Enter ribbon width: ";
	cin >> width;

	if (cin.fail() || width <= 0.0f)
	{
		cout << "Invalid width!\n";
		return -1;
	}

	// Load the control points from the project directory
	vector<Point2> controlPoints =
		LoadPoints("points.txt");

	if (controlPoints.size() < 4)
	{
		cout << "Could not load control points.\n";
		return -1;
	}

	// Generate spline curve
	vector<Point2> spline =
		GenerateSpline(controlPoints, 30);

	// Fit curve to OpenGL screen coordinates
	float fitScale = FitCurveToScreen(spline);

	// Apply same scaling to width
	width *= fitScale;

	// Generate ribbon geometry
	vector<GLfloat> vertices =
		GenerateRibbonVertices(spline, width);

	// Generate indices
	vector<GLuint> indices =
		GenerateRibbonIndices(
			(int)(vertices.size() / 8)
		);

	cout << "Loaded points: "
		<< controlPoints.size() << endl;

	cout << "Spline samples: "
		<< spline.size() << endl;

	cout << "Ribbon vertices: "
		<< vertices.size() / 8 << endl;

	cout << "Ribbon triangles: "
		<< indices.size() / 3 << endl;











	//Initialize GLFW
	glfwInit();

	//Set GLFW version to 3.3
	//tell GLFW we want to use OpenGL 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//tell GLFW we want to use the core profile
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	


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
	VBO VBO1(vertices.data(), vertices.size() * sizeof(GLfloat));
	// Generates Element Buffer Object and links it to indices
	EBO EBO1(indices.data(), indices.size() * sizeof(GLuint));

	// Each vertex contains three position floats followed by three color floats and two texture coordinates.
	// Links VBO attributes such as coordinates and colors and textures to VAO
	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0);
	VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	// Unbind all to prevent accidentally modifying them
	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();


	GLuint uniID = glGetUniformLocation(shaderProgram.ID, "scale");


	const char* imageName = "girl2.png";
	std::filesystem::path imagePath = std::filesystem::path("Input") / imageName;
	if (!std::filesystem::exists(imagePath))
		imagePath = imageName;

	const string texturePath = imagePath.string();
	Texture myTex(texturePath.c_str(), GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
	if (myTex.ID == 0)
		return -1;

	myTex.texUnit(shaderProgram, "texture0", 0);



	//main loop
	while (!glfwWindowShouldClose(window)) {
		//set the clear color to a dark blue
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		shaderProgram.Activate();
		glUniform1f(uniID, 0.5f);

		myTex.Bind();

		VAO1.Bind();
		//draw the triangle
		glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(),  GL_UNSIGNED_INT, 0);
		glfwSwapBuffers(window);
		//take care of all events
		glfwPollEvents();
	}


	VAO1.Delete();
	VBO1.Delete();
	EBO1.Delete();
	myTex.Delete();
	shaderProgram.Delete();	

	//clean up and exit
	glfwDestroyWindow(window);
	glfwTerminate();
	
	return 0; 
}