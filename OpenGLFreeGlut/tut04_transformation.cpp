#include <GL/freeglut.h>
#include <iostream>
using namespace std;
GLfloat rot = 0.0f;
int w = 500, h = 500;
void display() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Add OpenGL rendering commands here

    glColor3f(0.0f, 0.0f, 1.0f);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  
    glLoadIdentity(); // Reset the model-view matrix


    glScalef(0.5f, 0.5f, 1.0f);
    glTranslatef(0, 0.5f, 0);// Scale the square to half its size
    glRotatef(rot, 0.0, 0.0, 1.0);
    //using GL QUADS to draw a square
	glBegin(GL_QUADS);
    glVertex2f(-0.5f, -0.5f);
    glVertex2f(0.5f, -0.5f);
    glVertex2f(0.5f, 0.5f);
    glVertex2f(-0.5f, 0.5f);
    glEnd();    

    glutSwapBuffers();
}
void init() {
    glEnable(GL_DEPTH_TEST); // Enable depth testing for 3D rendering
}
void idle() {
    rot += 1.0f; // Increment rotation angle
    if (rot >= 360.0f) rot -= 360.0f; // Keep angle within 0-360 degrees
    glutPostRedisplay(); // Request display update
}
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(w, h);
    glutCreateWindow("OpenGL Glut Tutorial");
    glutDisplayFunc(display);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}