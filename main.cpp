#define STB_IMAGE_IMPLEMENTATION
#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cmath>
#include "stb_image.h"

float lastX, lastY;
float yaw = 0.f; float pitch = 0.f; float radYaw, radPitch, dirX, dirY, dirZ;
float camX = 0; float camY = 1; float camZ = 0; float speed = 5.f;
float sensitivity = 0.05f; bool firstMouse = true;
float cT = 0; float dT = 0; float lT = 0;
double mouseX, mouseY; GLuint textura;
float xoffset, yoffset;

void processInput(GLFWwindow* window){
	if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
	if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
		camX += dirX * speed * dT;
		camZ += dirZ * speed * dT;
	}
	if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
		camX -= dirX * speed * dT;
		camZ -= dirZ * speed * dT;	
	}
	if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
		camX -= dirZ * speed * dT;
		camZ += dirX * speed * dT;
	}
	if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
		camX += dirZ * speed * dT;
		camZ -= dirX * speed * dT;
	}
}
void processarMouse(GLFWwindow* window){
	if(firstMouse){
		firstMouse = true;
		lastX = mouseX;
		lastY = mouseY;
	}
	glfwGetCursorPos(window, &mouseX, &mouseY);
	xoffset = mouseX - lastX;
	yoffset = lastY - mouseY;
	lastX = mouseX;
	lastY = mouseY;
	xoffset *= sensitivity;
	yoffset *= sensitivity;
	yaw += xoffset;
	pitch += yoffset;
	radYaw = yaw * 3.14159f / 180.f;
	radPitch = pitch * 3.14159f / 180.f;
	dirX = cosf(radYaw) * cosf(radPitch);
	dirY = sinf(radPitch);
	dirZ = sinf(radYaw) * cosf(radPitch);
}
void calcularDeltatime(){
	cT = glfwGetTime();
	dT = cT - lT;
	lT = cT;
}
void criarTextura(const char* caminho){
	int larg, alt, canais;
	unsigned char* data = stbi_load(caminho, &larg, &alt, &canais, 0);
	GLenum formato;
	if(canais == 4){
		formato = GL_RGBA;
	} else if(canais == 3){
		formato = GL_RGB;
	} else {
		formato = GL_RED;
	}
	glGenTextures(1, &textura);
	glBindTexture(GL_TEXTURE_2D, textura);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, formato, larg, alt, 0, formato,
			GL_UNSIGNED_BYTE, data);
	stbi_image_free(data);
}
void desenharCubo(float larg, float alt, float prf){
	float x = 0; float y = 0; float z = 0;
	float xd = x+larg; float yd = y+alt; float zd = z+prf;
	glBegin(GL_QUADS); //cima
	glVertex3f(x, yd, z);
	glVertex3f(xd, yd, z);
	glVertex3f(xd, yd, zd);
	glVertex3f(x, yd, zd);
	glEnd();
	glBegin(GL_QUADS); //baixo
	glVertex3f(x, y, z);
	glVertex3f(xd, y, z);
	glVertex3f(xd, y, zd);
	glVertex3f(x, y, zd);
	glEnd();
	glBegin(GL_QUADS); //esquerda
	glVertex3f(x, y, z);
	glVertex3f(x, yd, z);
	glVertex3f(x, yd, zd);
	glVertex3f(x, y, zd);
	glEnd();
	glBegin(GL_QUADS); //direita
	glVertex3f(xd, y, z);
	glVertex3f(xd, yd, z);
	glVertex3f(xd, yd, zd);
	glVertex3f(xd, y, zd);
	glEnd();
	glBegin(GL_QUADS); //frente
	glVertex3f(x, y, z);
	glVertex3f(xd, y, z);
	glVertex3f(xd, yd, z);
	glVertex3f(x, yd, z);
	glEnd();
	glBegin(GL_QUADS); //tras
	glVertex3f(x, y, zd);
	glVertex3f(xd, y, zd);
	glVertex3f(xd, yd, zd);
	glVertex3f(x, yd, zd);
	glEnd();
}
void desenharCatnap(float x, float y, float z, float width, float height){
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textura);
	glBegin(GL_QUADS);
		glTexCoord2f(0, 1);
		glVertex3f(x, y, z);
		glTexCoord2f(1, 1);
		glVertex3f(x+width, y, z);
		glTexCoord2f(1, 0);
		glVertex3f(x+width, y-height, z);
		glTexCoord2f(0, 0);
		glVertex3f(x, y-height, z);
	glEnd();
	glDisable(GL_TEXTURE_2D);
}

int main(){
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(1024, 600, "IFSP", glfwGetPrimaryMonitor(), NULL);
	glfwMakeContextCurrent(window);
	glEnable(GL_DEPTH_TEST);
	glClearColor(0.4f, 0.6f, 0.8f, 1.0f);
	stbi_set_flip_vertically_on_load(true);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	criarTextura("catnap.jpg");
	while(!glfwWindowShouldClose(window)){
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		processInput(window);
		if (pitch > 89.f) pitch = 89.f;
		if( pitch < -89.f) pitch = -89.f;
		processarMouse(window);
		/*cT = glfwGetTime();
		dT = cT - lT;
		lT = cT; */
		calcularDeltatime();
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		gluPerspective(45.f, 1024/600, 0.1, 100);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		gluLookAt(camX, camY, camZ, camX+dirX, camY+dirY, camZ+dirZ, 0, 1, 0);
		glPushMatrix();
		glTranslatef(-5, 0, -5);
		desenharCubo(25, 0.1, 25);
		glPopMatrix();

		glPushMatrix();
		glTranslatef(0, 1, 10);
		desenharCubo(1, 5, 1);
		glPopMatrix();

		desenharCatnap(1, 8, 8, 8, 5);
		desenharCatnap(-2, 4, 5, 3, 2.1);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glfwTerminate();
	return 0;
}
