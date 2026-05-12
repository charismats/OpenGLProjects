#include <GL/freeglut.h>

void display() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    // Add OpenGL rendering commands here

    glColor3f(0.0f, 0.0f, 1.0f);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    
	//using GL QUADS to draw a square
    //glBegin(GL_QUADS);
    //glVertex2f(-0.5f, -0.5f);
    //glVertex2f(0.5f, -0.5f);
    //glVertex2f(0.5f, 0.5f);
    //glVertex2f(-0.5f, 0.5f);    
    //glEnd();

	//using GL TRIANGLE_FAN to draw a square
    glBegin(GL_TRIANGLES);
	glVertex2f(-0.5f, -0.5f); //bottom left
	glVertex2f(0.5f, -0.5f); //bottom right
	glVertex2f(0.5f, 0.5f); //top right

	glVertex2f(-0.5f, -0.5f); //bottom left
	glVertex2f(0.5f, 0.5f); //top right
	glVertex2f(-0.5f, 0.5f); //top left
    glEnd();
    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL Glut Tutorial");
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}