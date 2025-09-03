#include "include/glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "camera.h"
#include "mesh.h"
#include "obj_reader.h"

#define SCR_WIDTH 1920
#define SCR_HEIGHT 1080

float deltaTime = 0.0f;	// Time between current frame and last frame
float lastFrame = 0.0f; // Time of last frame

camera main_camera;

int field[3][3][3];
glm::vec3 cursor_pos = glm::vec3(0,0,0);

bool is_mouse_pressed = false;
bool is_X = true;

float lerp(float a, float b, float weight)
{
    return a * weight + b * (1 - weight);
}

void clear_field() {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			for (int k = 0; k < 3; k++) {
				field[i][j][k] = 0;
			}
		}
	}
}
/*
int get_cell(int x, int y, int z) {
	
}

bool is_cell_loosed(int x, int y, int z) {
	int tmp = 0;

	for (int i = x - 2; i < x + 2; i++) {
		if (field[i][y][z] != 0 ) {
			tmp++;
		}
	}
	if (tmp >= 3) loose(field[x][y][z]);
	tmp = 0;
	for (int i = y - 2; i < y + 2; i++) {
		if (field[x][i][z] != 0 ) {
			tmp++;
		}
	}
	if (tmp >= 3) loose(field[x][y][z]);
	tmp = 0;
	for (int i = z - 2; i < z + 2; i++) {
		if (field[x][y][i] != 0 ) {
			tmp++;
		}
	}
	if (tmp >= 3) loose(field[x][y][z]);
	tmp = 0;



	for (int i = x - 2; i < x + 2; i++) {
		for (int j = y - 2; j < y + 2; j++) {
			for (int k = z - 2; k < z + 2; k++) {
				if (field[i][y][z] != 0 ) {
					tmp++;
				}
			}
		}		
	}
	if (tmp >= 3) loose(field[x][y][z]);
	tmp = 0;
}
void check_for_loose() {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			for (int k = 0; k < 3; k++) {

			}
		}
	}
}
*/
void loose(int lost_type) {
	std::cout << "you loche XDDD" << lost_type << std::endl;	
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    
	if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
    	cursor_pos.y = 2;
	if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
    	cursor_pos.y = 0;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
    	cursor_pos.y = -2;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    	cursor_pos = glm::vec3(2,cursor_pos.y,2);
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    	cursor_pos = glm::vec3(0,cursor_pos.y,2);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    	cursor_pos = glm::vec3(-2,cursor_pos.y,2);
    
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    	cursor_pos = glm::vec3(2,cursor_pos.y,0);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    	cursor_pos = glm::vec3(0,cursor_pos.y,0);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    	cursor_pos = glm::vec3(-2,cursor_pos.y,0);
    
	if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
    	cursor_pos = glm::vec3(2,cursor_pos.y,-2);
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
    	cursor_pos = glm::vec3(0,cursor_pos.y,-2);
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
    	cursor_pos = glm::vec3(-2,cursor_pos.y,-2);
	
    if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS && field[(int)cursor_pos.x / 2 + 1][(int)cursor_pos.y / 2 + 1][(int)cursor_pos.z / 2 + 1] == 0) {
		if (is_X) field[(int)cursor_pos.x / 2 + 1][(int)cursor_pos.y / 2 + 1][(int)cursor_pos.z / 2 + 1] = 1;
		else field[(int)cursor_pos.x / 2 + 1][(int)cursor_pos.y / 2 + 1][(int)cursor_pos.z / 2 + 1] = 2;
		is_X = !is_X;
	}
    
	if (glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_PRESS)
		clear_field();
}

float yaw = 90.0f, pitch = 90.0f;
bool firstMouse = true;
float lastX = 0, lastY = 0;
void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}
  
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 
	lastX = xpos;
    lastY = ypos;
	
	if (is_mouse_pressed) {

	float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;
	
    yaw   += xoffset;
    pitch += yoffset;
	
    if(pitch > 89.0f)
        pitch = 89.0f;
    if(pitch < -89.0f)
        pitch = -89.0f;
	
		main_camera.update_mouse(yaw, pitch);
	}
}

void mouse_scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
	main_camera.far = glm::clamp(main_camera.far + (yoffset * -1), (double)4.0f, (double)16.0f);
	main_camera.update_mouse(yaw, pitch);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
    	is_mouse_pressed = true;
		
	}
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
    	is_mouse_pressed = false;
	}
}

int main() {
	clear_field();

	glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "speres and stars", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwSetScrollCallback(window, mouse_scroll_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

	Shader main_shader("vmain.glsl", "fmain.glsl");

	glEnable(GL_BLEND); 
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);
	glFrontFace(GL_CW);
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	
	obj_reader rdr;
	rdr.read_vertices("./media/obj/field.obj");
	mesh field_mesh = rdr.create_mesh(&main_shader);
	field_mesh.position.y = -1.0f;

	rdr.clear_vertices();
	rdr.read_vertices("./media/obj/chosed.obj");
	mesh chosed = rdr.create_mesh(&main_shader);

	rdr.clear_vertices();
	rdr.read_vertices("./media/obj/asterisk.obj");
	mesh X = rdr.create_mesh(&main_shader);
	
	rdr.clear_vertices();
	rdr.read_vertices("./media/obj/sphere.obj");
	mesh O = rdr.create_mesh(&main_shader);
	
	while (!glfwWindowShouldClose(window)) {
		processInput(window);
		chosed.position.x = lerp(chosed.position.x, cursor_pos.x, 0.8f);
		chosed.position.y = lerp(chosed.position.y, cursor_pos.y, 0.8f);
		chosed.position.z = lerp(chosed.position.z, cursor_pos.z, 0.8f);

		main_shader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));
        main_shader.setVec3("lightColor", glm::vec3(0.5f, 0.5f, 0.5f));
        main_shader.setVec3("lightPos", main_camera.cameraPos);
        main_shader.setFloat("tran", 1.0f);
		main_shader.setFloat("u_time", glfwGetTime());
		main_shader.use();

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
		glm::mat4 view = main_camera.get_view(glm::vec3(0,0,0));
        glm::mat4 projection = glm::perspective(glm::radians(80.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
		main_shader.setMat4("projection", projection);
        main_shader.setMat4("view", view);
		
		field_mesh.drow();

		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				for (int k = 0; k < 3; k++) {
					if (field[i][j][k] == 1) {
						X.position = glm::vec3(i * 2 - 2, j * 2 - 2, k * 2 - 2);
						X.drow();
					}
					if (field[i][j][k] == 2) {
						O.position = glm::vec3(i * 2 - 2, j * 2 - 2, k * 2 - 2);
						O.drow();
					}
				}
			}
		}

        main_shader.setFloat("tran", glm::abs(sin(glfwGetTime() * 2) * 0.5));
		main_shader.setVec3("objectColor", glm::vec3(0.0f, 1.0f, 0.0f));
		chosed.drow();

		glfwSwapBuffers(window);
    	glfwPollEvents();
	}

	main_shader.kill_shader();
	glfwTerminate();

	return 0;
}
