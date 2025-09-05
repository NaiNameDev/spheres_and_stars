#include "include/glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//bruh why glm does not have lerp bruh
float lerp(float a, float b, float t)
{
    return a * t + b * (1 - t);
}

#include "shader.h"
#include "camera.h"
#include "mesh.h"
#include "obj_reader.h"

#define SCR_WIDTH 1920
#define SCR_HEIGHT 1080

//visuals
float now_color_r = 0.1f;
float now_color_b = 0.0f;
bool do_shake = false;

//delta
float deltaTime = 0.0f;	// Time between current frame and last frame
float lastFrame = 0.0f; // Time of last frame

//field stuff
int field[3][3][3];
glm::vec3 cursor_pos = glm::vec3(0,0,0);

//turn
bool is_mouse_pressed = false;
bool is_X = true;
bool can_set = true;

//camera
camera main_camera;
float yaw = 90.0f, pitch = 0.0f;
bool firstMouse = true;
float lastX = 0, lastY = 0;

void clear_field() {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			for (int k = 0; k < 3; k++) {
				field[i][j][k] = 0;
			}
		}
	}
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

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
	}
}

void mouse_scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
	main_camera.far = glm::clamp(main_camera.far + (yoffset * -1), (double)4.0f, (double)16.0f);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
    	is_mouse_pressed = true;
		
	}
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
    	is_mouse_pressed = false;
	}
}

int get_tile_safe(int x, int y, int z) {
	if (x >= 0 && x < 3 && y >= 0 && y < 3 && z >= 0 && z < 3) {
		//std::cout << x << ", "<< y << ", "<< z << ", " << std::endl;
		return field[x][y][z];
	}
	return 0;
}

int check_win_dir(int cx, int cy, int cz, int dx, int dy, int dz) {
	int Xcnt = 0;
	int Ocnt = 0;
	
	for (int i = -2; i < 3; i++) {
		int tmp = get_tile_safe(cx + (dx * i), cy + (dy * i), cz + (dz * i));
		if (tmp == 1) Xcnt++;
		if (tmp == 2) Ocnt++;
		
		if (Xcnt > 2) return 1;
		if (Ocnt > 2) return 2;
	}

	return 0;
}

//is this sigma??
int hardcode_shit(int x, int y, int z) {
	int tmp;

	tmp = check_win_dir(x, y, z, 0, 0, 1);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, 0, 1, 0);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, 1, 0, 0);
	if (tmp) return tmp;
	
	tmp = check_win_dir(x, y, z, -1, 1, -1);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, -1, 1, 1);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, 1, 1, -1);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, 1, 1, 1);
	if (tmp) return tmp;

	tmp = check_win_dir(x, y, z, 1, 1, 0);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, -1, 1, 0);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, 0, 1, 1);
	if (tmp) return tmp;
	tmp = check_win_dir(x, y, z, 0, 1, -1);
	if (tmp) return tmp;
	
	return 0;
}

// 0 - nobody win, 1 - X win, 2 - O win
int check_win() {
	int tmp;

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			for (int k = 0; k < 3; k++) {
				tmp = hardcode_shit(i, j, k);
				if (tmp) return tmp;
			}
		}
	}
	return 0;
}

void processInput(GLFWwindow *window)
{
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
	
    if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS && field[(int)cursor_pos.x / 2 + 1][(int)cursor_pos.y / 2 + 1][(int)cursor_pos.z / 2 + 1] == 0 && can_set) {
		if (is_X) field[(int)cursor_pos.x / 2 + 1][(int)cursor_pos.y / 2 + 1][(int)cursor_pos.z / 2 + 1] = 1;
		else field[(int)cursor_pos.x / 2 + 1][(int)cursor_pos.y / 2 + 1][(int)cursor_pos.z / 2 + 1] = 2;
		
		int win = check_win();
		if (win) {
			can_set = false;
			if (win == 1) now_color_r += 0.5;
			if (win == 2) now_color_b += 0.5;
		}
		else {
			is_X = !is_X;
		}
		do_shake = true;
	}
	if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS) {
    	yaw = 90;
		pitch = 0;
	}

	if (glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_PRESS) {
		clear_field();
		is_X = true;
		can_set = true;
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
    
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "spheres and stars", NULL, NULL);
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
	
	float timer_int = 0.15f;
	float timer_cntr = 0.0f;

	while (!glfwWindowShouldClose(window)) {
		main_camera.update_mouse(yaw, pitch);
		processInput(window);
		chosed.position.x = lerp(chosed.position.x, cursor_pos.x, 0.8f);
		chosed.position.y = lerp(chosed.position.y, cursor_pos.y, 0.8f);
		chosed.position.z = lerp(chosed.position.z, cursor_pos.z, 0.8f);

		main_shader.setVec3("objectColor", glm::vec3(0.9f + now_color_r, 1.0f, 0.9f + now_color_b));
        main_shader.setVec3("lightColor", glm::vec3(0.5f + now_color_r, 0.5f, 0.5f + now_color_b));
        main_shader.setVec3("lightPos", main_camera.cameraPos);
        main_shader.setFloat("tran", 1.0f);
		main_shader.setFloat("u_time", glfwGetTime());
		main_shader.use();

		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;
		
		if (do_shake) {
			timer_cntr += deltaTime;
			main_camera.update_mouse_fast(yaw + rand()%100 / 25.0, pitch + rand()%100 / 25.0);
			if (timer_cntr > timer_int) {
				timer_cntr = 0.0f;
				do_shake = false;
			}
		}

		if (is_X) {
			now_color_r = lerp(now_color_r, 0.2f, 0.95);
			now_color_b = lerp(now_color_b, 0.0f, 0.95);
		}
		else {
			now_color_b = lerp(now_color_b, 0.2f, 0.95);
			now_color_r = lerp(now_color_r, 0.0f, 0.95);
		}
		glClearColor(now_color_r, 0.0f, now_color_b, 1.0);
        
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
						main_shader.setVec3("objectColor", glm::vec3(0.9f + now_color_r, 0.7f, 0.7f + now_color_b));
						X.position = glm::vec3(i * 2 - 2, j * 2 - 2, k * 2 - 2);
						X.drow();
					}
					if (field[i][j][k] == 2) {
						main_shader.setVec3("objectColor", glm::vec3(0.7f + now_color_r, 0.7f, 0.9f + now_color_b));
						O.position = glm::vec3(i * 2 - 2, j * 2 - 2, k * 2 - 2);
						O.drow();
					}
				}
			}
		}

        main_shader.setFloat("tran", glm::abs(sin(glfwGetTime() * 2) * 0.5));
		main_shader.setVec3("objectColor", glm::vec3(0.0f + now_color_r, 1.0f, 0.0f + now_color_b));
		chosed.drow();

		glfwSwapBuffers(window);
    	glfwPollEvents();
	}

	main_shader.kill_shader();
	glfwTerminate();

	return 0;
}
