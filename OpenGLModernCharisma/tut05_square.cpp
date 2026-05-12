#include <iostream>
#include "shader.h"
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;


float red = 0.0f;
float green = 0.0f;
float blue = 0.0f;
int colormodr = 1;
int colormodg = 1;
int colormodb = 1;

float vertices[] = {
	// positions         // colors
	 0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  // bottom right
	-0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  // bottom left
	-0.5f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f,   // top left
     0.5f, 0.5f, 0.0f,   1.0f, 1.0f, 0.0f,  // top right
};
unsigned int indices[] = {  // note that we start from 0!
		1, 0, 3,  // first Triangle
		3, 2, 1   // second Triangle
};
bool initGL() {
	if (glewInit() != GLEW_OK)
		return GL_FALSE;
	return GL_TRUE;
}

void initWindow() {
	glClearColor(red, green, blue, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

}
unsigned int  initShader() {

	unsigned int shaderProgram = createShaderProgram("tut04_vertex.txt", "tut04_fragment.txt");

	return shaderProgram;
}
void UpdateScene() {
	//Update the colors of our scene
	red += colormodr * 0.005f;
	green += colormodg * 0.002f;
	blue += colormodb * 0.001f;

	if (red >= 1.0f || red <= 0.0f)
		colormodr *= -1;
	if (green >= 1.0f || green <= 0.0f)
		colormodg *= -1;
	if (blue >= 1.0f || blue <= 0.0f)
		colormodb *= -1;
}

void renderScene() {
	//cout << "red : " << red << endl;

	glClearColor(red, green, blue, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

}


int main(int argc, char* argv[]) {

	if (!glfwInit())
	{
		cout << "Cannot initialize GLFW library" << endl;
		glfwTerminate();
		return -1;
	}
	GLFWimage images[1];
	images[0].pixels = stbi_load("opengl.png", &images[0].width, &images[0].height, 0, 4); // Force 4 channels (RGBA)

	GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Charisma", nullptr, nullptr);
	if (!window) {
		cout << "Cannot initialize GLFW Window" << endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	if (!initGL()) {
		cout << "Cannot initialize GLEW" << endl;
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}

	unsigned int shaderProgram = initShader();

	unsigned int VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	
	// bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	// color attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	// You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
	// VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
	glBindVertexArray(0);
	glfwSetWindowIcon(window, 1, images);
	initWindow();

	while (!glfwWindowShouldClose(window)) {

		// draw our first triangle
		glUseProgram(shaderProgram);
		glBindVertexArray(VAO); // seeing as we only have a single VAO there's no need to bind it every time, but we'll do so to keep things a bit more organized
		//glDrawArrays(GL_TRIANGLES, 0, 3);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		// glBindVertexArray(0); // no need to unbind it every time 

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	stbi_image_free(images[0].pixels);
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}