#include  <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <iomanip>

#include "shaderClass.h"
#include "camera.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;
bool firstMouse = true;
bool running = true;

float SCR_WIDTH = 1920.0f;
float SCR_HEIGHT = 900.0f;
float deltaTime = 0.0f;
float lastFrame = 0.0f;
float lastX = 400, lastY = 300;
Camera camera(glm::vec3(2.0f, 1.0f, 0.0f));


void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);

}


void mouse_callback(GLFWwindow* window, double xpos, double ypos){
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos; // invertir y
	lastX = xpos;
	lastY = ypos;

	camera.ProcessMouseMovement(xoffset, yoffset);
}


void processInput(GLFWwindow* window) {


	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(FORWARD,deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(LEFT, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(RIGHT, deltaTime);
	}

}


int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	const GLFWvidmode* mode = glfwGetVideoMode(monitor);
	GLFWwindow* window = glfwCreateWindow(1360, 900, "kiminayo kimi nandayo", monitor, NULL);
	glfwSetCursorPosCallback(window, mouse_callback);

	glfwSetWindowMonitor(window, monitor, 0,0, mode->width,mode->height,mode->refreshRate);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	if (window == NULL) {
		cout << "Fallo al abrir la ventana." << endl;
		glfwTerminate();
		return -1;

	}
	glfwMakeContextCurrent(window);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	//iniciamos glad antes de hacer llamado a opengl
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		cout << "Fallo al inciar glad" << endl;
		return -1;
	}
	






	shaderClass shaderGrid("grid.vert", "grid.frag");
	shaderClass shaderClass("shader.vert", "shader.frag");

	// VBO - Vertex Buffer Object
	float vertices[] = {

	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f
	};



	glm::vec3 cubePositions[] = {
		glm::vec3(0.0f,  0.0f,  0.0f),
		glm::vec3(0.0f,	 0.0f,  1.0f),
		glm::vec3(1.0f,  0.0f,	2.0f),
	};


	float plane[] = {
		 -1000.0f, 0.0f, -1000.0f,
		 1000.0f, 0.0f, -1000.0f,
		 1000.0f, 0.0f,  1000.0f,

		 1000.0f, 0.0f,  1000.0f,
		-1000.0f, 0.0f,  1000.0f,
		-1000.0f, 0.0f, -1000.0f
	};

	unsigned int planeVAO, planeVBO;
	glGenVertexArrays(1, &planeVAO);
	glGenBuffers(1, &planeVBO);

	glBindVertexArray(planeVAO);

	glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(plane), plane, GL_STATIC_DRAW);
	
	glVertexAttribPointer(0, 3 , GL_FLOAT , GL_FALSE , 3 * sizeof(float),(void*)0);
	glEnableVertexAttribArray(0);

	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//VAO - Vertex Array Object
	//que vbo usar, como están organizados los datos, y que atributos están activos.

	//Pos

	glVertexAttribPointer(
		0, //location = 0
		3, // x y z
		GL_FLOAT,
		GL_FALSE,
		5 * sizeof(float), //stride
		(void*)0 //offset
	);
	glEnableVertexAttribArray(0);

	//Color
	glVertexAttribPointer(
		1,
		2,
		GL_FLOAT,
		GL_FALSE,
		5 * sizeof(float),
		(void*)(3 * sizeof(float))
	);

	glEnableVertexAttribArray(1);



	unsigned int texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);

	//load image

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


	int width, height, nrChannels;
	stbi_set_flip_vertically_on_load(true);

	unsigned char* data = stbi_load("C:/Users/gamer/OneDrive/Imágenes/container.jpg", &width, &height, &nrChannels, 0);
	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		cout << "FAILED TO LOAD TEXTURE\n" << endl;
	}


	stbi_image_free(data);




	//image2 



	unsigned int texture2;
	glGenTextures(1, &texture2);
	glBindTexture(GL_TEXTURE_2D, texture2);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);



	//load image

	unsigned char* data2 = stbi_load("C:/Users/gamer/OneDrive/Imágenes/chankis.jpg", &width, &height, &nrChannels, 0);
	if (data2) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data2);
		glGenerateMipmap(GL_TEXTURE_2D);

	}
	else {
		cout << "FAILED TO LOAD TEXTURE\n" << endl;
	}


	stbi_image_free(data2);





	glUniform1i(glGetUniformLocation(shaderClass.ID, "texture1"), 0);
	shaderClass.setInt("texture2", 1);


	glm::mat4 projection;
	glm::mat4 model = glm::mat4(1.0f);

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

	while (!glfwWindowShouldClose(window)) {
		processInput(window);
		//rendering aca

		glm::mat4 view = camera.GetViewMatrix();


		glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


		
		projection = glm::perspective(glm::radians(camera.Fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 1000.0f);
		//view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);



		shaderGrid.use();
		shaderGrid.setMat4("MVP", projection * view);
		shaderGrid.setVec3("cameraPos",camera.Position);
		glBindVertexArray(planeVAO);
		glDrawArrays(GL_TRIANGLES, 0, 6);


		



		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, texture2);
		shaderClass.use();





		unsigned int viewLoc = glGetUniformLocation(shaderClass.ID, "view");
		unsigned int projLoc = glGetUniformLocation(shaderClass.ID, "projection");
		unsigned int modelLoc = glGetUniformLocation(shaderClass.ID, "model");

		glUniformMatrix4fv(viewLoc, 1, GL_FALSE,glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

		float time = glfwGetTime();





		for (int i = 0; i < 3; i++) 
		{
			glm::mat4 model = glm::mat4(1.0f);
			
			model = glm::translate(model,cubePositions[i]);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

			

			glBindVertexArray(VAO);
			glDrawArrays(GL_TRIANGLES, 0, 36);

			
		}

		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;






		//nota  --  glBufferData is a function specifically targeted to copy user-defined data into the currently bound buffer.

		//BUFFERS
		glfwSwapBuffers(window);
		//FUNCION POLL checa sise triggea algun evento (como input de teclado, moviemiento de mouse, resize de ventana, y llama a la funcion correspondiente. (en la que podemos registrar via callback methods.))
		glfwPollEvents();





		

	}
	glfwTerminate();
	return 0;
	//este triangulo me salvo, gracias



}
/*NOTES
	* VBO
	The next step is binding the VBO to a target using glBindBuffer().
	This tells OpenGL which purpose this buffer will serve.
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	The target GL_ARRAY_BUFFER indicates this buffer will hold vertex
	attributes (positions, colors, texture coordinates, etc.).

	Binding is like saying: "From now on,
	whenever we talk about GL_ARRAY_BUFFER, we mean this locker."
	The target GL_ARRAY_BUFFER indicates this buffer will hold vertex attributes
	(positions, colors, texture coordinates, etc.).

	Binding is like saying:
	"From now on, whenever we talk about GL_ARRAY_BUFFER, we mean this lock

	*/

	/*The position data of the triangle does not change,
	is used a lot, and stays the same for every render
	call so its usage type should best be GL_STATIC_DRAW.
	If, for instance, one would have a buffer with data that is likely to change frequently,
	a usage type of GL_DYNAMIC_DRAW ensures the graphics card will place the data in memory that allows for faster writes. */
