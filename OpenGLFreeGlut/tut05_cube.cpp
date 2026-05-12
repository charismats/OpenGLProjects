#include <GL/freeglut.h>
#include <iostream>
using namespace std;
GLfloat rot = 0.0f;
int w = 500, h = 500;

void reshape(int w, int h) {
    if (h == 0) h = 1; // Prevent division by zero
    float aspect = (float)w / (float)h;
	cout << "aspect : " << aspect << endl;
    // Set the viewport to cover the new window size
    glViewport(0, 0, w, h);
    
    
    // Switch to Projection Matrix to set up the viewing volume
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Set up perspective projection
    // fovy: 45 degree vertical field of view
    // aspect: match the window's width/height ratio
    // zNear: objects closer than 0.1 units are clipped
    // zFar: objects further than 100 units are clipped
    gluPerspective(45.0, aspect, 0.1, 100.0);
    glutPostRedisplay();
    // Switch back to Modelview Matrix for rendering objects
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void drawCube() {
    glBegin(GL_QUADS); // Begin drawing quads

    // Front Face (positive z)
    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glVertex3f(-0.5f, -0.5f, 0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f);

    // Back Face (negative z)
    glColor3f(0.0f, 1.0f, 0.0f); // Green
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, -0.5f);

    // Top Face (positive y)
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glVertex3f(-0.5f, 0.5f, -0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);

    // Bottom Face (negative y)
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f);
    glVertex3f(-0.5f, -0.5f, 0.5f);

    // Right Face (positive x)
    glColor3f(1.0f, 0.0f, 1.0f); // Magenta
    glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f);

    // Left Face (negative x)
    glColor3f(0.0f, 1.0f, 1.0f); // Cyan
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f, -0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);

    glEnd();
}
void display() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Add OpenGL rendering commands here

    glColor3f(0.0f, 0.0f, 1.0f);
    glPolygonMode(GL_FRONT, GL_FILL);
   
	glLoadIdentity(); // Reset the model-view matrix
   
	glScalef(0.5f, 0.5f, 1.0f);
   // glTranslatef(0, 0.5f, 0);// Scale the square to half its size
    glRotatef(rot, 0.0, 1.0, 0.0);
    //using GL QUADS to draw a square
    drawCube();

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
    glutReshapeFunc(reshape);
    glutCreateWindow("OpenGL Glut Tutorial");
    glutDisplayFunc(display);
	glutIdleFunc(idle);
   
    glutMainLoop();
    return 0;
}