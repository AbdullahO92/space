#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cmath>
#include "tools/Polygon.h"
#include "tools/Cube.h"
#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>
#include <learnopengl/model_animation.h>
#include "stb_image.h"
#include <iostream>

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

const int ORBIT_POINTS = 100;
static unsigned int orbitVAO = 0;
static unsigned int orbitVBO = 0;

//vec3 lightPos(0.0f, -2.5f, 0.0f);
//vec3 firstLight(0.0f, -2.5f, 0.0f);
vec3 sunLight(-30.0f, 0.0f, 0.0f);
vec3 moonLight(6.4f, 0.0f, 0.0f);

bool blinn = false;

float earthOrbitAngle = 0.0f;
float moonOrbitAngle = 0.0f;
float earthRotationAngle = 0.0f;
float orbitSpeed = 1.0f;
bool pauseMotion = false;
bool goSolarEclipse = false;
bool goLunarEclipse = false;

void processInput(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void drawOrbit(float radius, vec3 center)
{
 if (orbitVAO == 0)
 {
 glGenVertexArrays(1, &orbitVAO);
 glGenBuffers(1, &orbitVBO);

 glBindVertexArray(orbitVAO);
 glBindBuffer(GL_ARRAY_BUFFER, orbitVBO);
 glBufferData(GL_ARRAY_BUFFER, ORBIT_POINTS * 8 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

 glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
 glEnableVertexAttribArray(0);
 glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
 glEnableVertexAttribArray(1);
 glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
 glEnableVertexAttribArray(2);
 }

 vector<float> orbitVertices;
 orbitVertices.reserve(ORBIT_POINTS * 8);
 for (int i = 0; i < ORBIT_POINTS; i++)
 {
 float angle = i / static_cast<float>(ORBIT_POINTS) * 2.0f * 3.14159f;
 float x = cos(angle) * radius + center.x;
 float z = sin(angle) * radius + center.z;
 orbitVertices.push_back(x);
 orbitVertices.push_back(center.y);
 orbitVertices.push_back(z);
 orbitVertices.push_back(0.0f);
 orbitVertices.push_back(1.0f);
 orbitVertices.push_back(0.0f);
 orbitVertices.push_back(0.0f);
 orbitVertices.push_back(0.0f);
 }

 glBindVertexArray(orbitVAO);
 glBindBuffer(GL_ARRAY_BUFFER, orbitVBO);
 glBufferSubData(GL_ARRAY_BUFFER, 0, orbitVertices.size() * sizeof(float), orbitVertices.data());
 glDrawArrays(GL_LINE_LOOP, 0, ORBIT_POINTS);
 glBindVertexArray(0);
}

int main()
{
        if (!glfwInit())
        {
                return -1; // فشل تهيئة GLFW
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

        GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Space", NULL, NULL);
        if (!window)
        {
                glfwTerminate();
                return -1; // فشل إنشاء النافذة
        }

        glfwMakeContextCurrent(window);
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
        glfwSetCursorPosCallback(window, mouse_callback);
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
                glfwTerminate();
                return -1; // فشل تحميل GLAD
        }

        Shader allShader("./shaders/vs/L5.vs", "./shaders/fs/L5-Model.fs");
        int linkStatus = 0;
        glGetProgramiv(allShader.ID, GL_LINK_STATUS, &linkStatus);
        if (linkStatus == 0)
        {
                char infoLog[1024];
                glGetProgramInfoLog(allShader.ID, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_FAILED\n" << infoLog << std::endl;
                glfwTerminate();
                return -1;
        }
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

        while (!glfwWindowShouldClose(window))
        {

        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        if (!pauseMotion)
        {
        earthOrbitAngle += deltaTime * 0.5f * orbitSpeed; // دوران الأرض حول الشمس
        moonOrbitAngle += deltaTime * 1.5f * orbitSpeed; // دوران القمر حول الأرض
        earthRotationAngle += deltaTime * 2.0f * orbitSpeed; // دوران الأرض حول نفسها
        }

        vec3 earthPos = sunLight + vec3(cos(earthOrbitAngle) * 15.0f, 0.0f, sin(earthOrbitAngle) * 15.0f);
        vec3 moonPos = earthPos + vec3(cos(moonOrbitAngle) * 6.4f, 0.0f, sin(moonOrbitAngle) * 6.4f);

        vec3 sunToEarth = normalize(earthPos - sunLight);
        vec3 sunToMoon = normalize(moonPos - sunLight);
        float alignValue = dot(sunToEarth, sunToMoon);
        float moonDistanceFromSun = length(moonPos - sunLight);
        float earthDistanceFromSun = length(earthPos - sunLight);

        if (goSolarEclipse && alignValue > 0.99f && moonDistanceFromSun < earthDistanceFromSun)
        {
        pauseMotion = true; // وقف الحركة عند كسوف شمسي
        goSolarEclipse = false;
        }

        if (goLunarEclipse && alignValue < -0.99f && moonDistanceFromSun > earthDistanceFromSun)
        {
        pauseMotion = true; // وقف الحركة عند خسوف قمري
        goLunarEclipse = false;
        }

        processInput(window);

        glClearColor(0.12f, 0.12f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        allShader.use();

        projection = perspective(radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        allShader.setMat4("projection", projection);

        view = camera.GetViewMatrix();
        allShader.setMat4("view", view);

        allShader.setVec3("objectColor", vec3(5.0f, 5.0f, 5.0f));
        allShader.setVec3("viewPos", camera.Position);

        mat4 sunModel = mat4(1.0f);
        sunModel = translate(sunModel, vec3(-30.0f, 0.0f, 0.0f));
        sunModel = scale(sunModel, vec3(1.0f));
        allShader.setMat4("model", sunModel);
        sun.Draw(allShader);

        mat4 moonModel = mat4(1.0f);
        moonModel = translate(moonModel, moonPos);
        moonModel = scale(moonModel, vec3(1.1f));
        allShader.setMat4("model", moonModel);
        moon.Draw(allShader);

        mat4 earthModel = mat4(1.0f);
        earthModel = translate(earthModel, earthPos);
        earthModel = rotate(earthModel, earthRotationAngle, vec3(0.0f, 1.0f, 0.0f));
        earthModel = scale(earthModel, vec3(4.0f));
        allShader.setMat4("model", earthModel);
        earth.Draw(allShader);

        mat4 orbitModel = mat4(1.0f);
        allShader.setMat4("model", orbitModel);
        allShader.setVec3("objectColor", vec3(0.3f, 0.6f, 0.9f));
        drawOrbit(15.0f, sunLight); // مدار الأرض
        allShader.setVec3("objectColor", vec3(0.6f, 0.6f, 0.6f));
        drawOrbit(6.4f, earthPos); // مدار القمر حول الأرض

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

                        view = camera.GetViewMatrix();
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

        if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
        {
        orbitSpeed = 4.0f; // تسريع للحاق بالكسوف الشمسي
        pauseMotion = false;
        goSolarEclipse = true;
        goLunarEclipse = false;
        }

        if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS)
        {
        orbitSpeed = 4.0f; // تسريع للحاق بالخسوف
        pauseMotion = false;
        goSolarEclipse = false;
        goLunarEclipse = true;
        }

        if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
        {
        orbitSpeed = 1.0f; // رجوع للسرعة الطبيعية
        pauseMotion = false;
        goSolarEclipse = false;
        goLunarEclipse = false;
        }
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