#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include "tools/Polygon.h"
#include "tools/Cube.h"
#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>
#include <learnopengl/model.h>
#include "stb_image.h"

using namespace std;
using namespace glm;

int SCR_WIDTH = 1280;
int SCR_HEIGHT = 720;

Camera camera(vec3(0.0f, 0.0f, 4.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

//vec3 lightPos(0.0f, -2.5f, 0.0f);
//vec3 firstLight(0.0f, -2.5f, 0.0f);
vec3 sunLight(-30.0f, 0.0f, 0.0f);
vec3 moonLight(6.4f, 0.0f, 0.0f);

bool blinn = false;

void processInput(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main()
{
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Space", NULL, NULL);
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	Shader allShader("./shaders/vs/L5.vs", "./shaders/fs/L5-Model.fs");
	//Shader lightSourceShader("./shaders/vs/LightSource.vs", "./shaders/fs/LightSource.fs");

	glEnable(GL_DEPTH_TEST);

	stbi_set_flip_vertically_on_load(true);

	//vec3 pointLightPositions[] = {sunLight,moonLight};
	//vec3 pointLightColors[] = {vec3(0.1f, 0.1f, 0.1f),vec3(0.1f, 0.1f, 0.1f)};

	Model sun("./models/sun/scene.gltf");
	Model moon("./models/moon/scene.gltf");
	Model earth("./models/earth/scene.gltf");

	//Cube SunCube(sunLight, 5.0f, vec3(1.0f, 1.0f, 1.0f));
	//Cube MoonCube(moonLight, 3.0f, vec3(1.0f, 1.0f, 1.0f));
	mat4 projection = mat4(1.0f);
	mat4 view = mat4(1.0f);

	bool BPressed = false;

	while (!glfwWindowShouldClose(window))
	{
		
		float currentFrame = static_cast<float>(glfwGetTime());
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;
		float time = (float)glfwGetTime();

		processInput(window);

		glClearColor(0.12f, 0.12f, 0.12f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		allShader.use();

		projection = perspective(radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
		allShader.setMat4("projection", projection);

		view = view = camera.GetViewMatrix();
		allShader.setMat4("view", view);

		allShader.setVec3("objectColor", vec3(5.0f, 5.0f, 5.0f));
		allShader.setVec3("viewPos", camera.Position);

		mat4 sunModel = mat4(1.0f);
		sunModel = translate(sunModel, vec3(-30.0f, 0.0f, 0.0f));
		sunModel = scale(sunModel, vec3(1.0f));
		allShader.setMat4("model", sunModel);
		sun.Draw(allShader);

		mat4 moonModel = mat4(1.0f);
		moonModel = translate(moonModel, vec3(6.4f, 0.0f, 0.0f));
		moonModel = scale(moonModel, vec3(1.1f));
		allShader.setMat4("model", moonModel);
		moon.Draw(allShader);

		mat4 earthModel = mat4(1.0f);
		earthModel = translate(earthModel, vec3(15.0f, 0.0f, 0.0f));
		earthModel = rotate(earthModel, (float)glfwGetTime()*0.1f, vec3(0.0f, 1.0f, 0.0f));
		earthModel = scale(earthModel, vec3(4.0f));
		allShader.setMat4("model", earthModel);
		earth.Draw(allShader);

	/*	allShader.setVec3("pointLights[0].position", pointLightPositions[0]);
		allShader.setVec3("pointLights[0].ambient", pointLightColors[0].x * 0.1f, pointLightColors[0].y * 0.1f, pointLightColors[0].z * 0.1f);
		allShader.setVec3("pointLights[0].diffuse", pointLightColors[0].x, pointLightColors[0].y, pointLightColors[0].z);
		allShader.setVec3("pointLights[0].specular", pointLightColors[0].x, pointLightColors[0].y, pointLightColors[0].z);
		allShader.setFloat("pointLights[0].constant", 1.0f);
		allShader.setFloat("pointLights[0].linear", 0.14f);
		allShader.setFloat("pointLights[0].quadratic", 0.07f);*/

		/*lightSourceShader.use();
		projection = perspective(radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
		lightSourceShader.setMat4("projection", projection);

		view = view = camera.GetViewMatrix();
		lightSourceShader.setMat4("view", view);

		lightSourceShader.setVec3("pointLights[0].position", sunLight);
		lightSourceShader.setVec3("pointLights[0].ambient", vec3(1.0f, 1.0f, 1.0f));
		lightSourceShader.setVec3("pointLights[0].diffuse", vec3(1.0f, 1.0f, 1.0f));
		lightSourceShader.setVec3("pointLights[0].specular", vec3(1.0f, 1.0f, 1.0f));
		lightSourceShader.setFloat("pointLights[0].constant", 1.0f);
		lightSourceShader.setFloat("pointLights[0].linear", 0.09f);
		lightSourceShader.setFloat("pointLights[0].quadratic", 0.032f);

		mat4 model = mat4(1.0f);
		model = translate(model, sunLight);
		model = scale(model, vec3(0.2f));
		lightSourceShader.setMat4("model", model);
		SunCube.draw(lightSourceShader);*/


		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.ProcessKeyboard(FORWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.ProcessKeyboard(LEFT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.ProcessKeyboard(RIGHT, deltaTime);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
	float xpos = static_cast<float>(xposIn);
	float ypos = static_cast<float>(yposIn);

	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

	lastX = xpos;
	lastY = ypos;

	camera.ProcessMouseMovement(xoffset, yoffset);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}
