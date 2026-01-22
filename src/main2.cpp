#include <GL/glut.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

float theta[] = {0.0, 0.0, 0.0};

float vertices[][3] = {
    {-0.5,-0.5,-0.5}, {0.5,-0.5,-0.5}, {0.5,0.5,-0.5}, {-0.5,0.5,-0.5},
    {-0.5,-0.5,0.5}, {0.5,-0.5,0.5}, {0.5,0.5,0.5}, {-0.5,0.5,0.5}
};

float colors[][3] = {
    {0,0,0}, {1,0,0}, {1,1,0}, {0,1,0},
    {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1}
};

void quad(int a, int b, int c, int d) {
    glBegin(GL_QUADS);
        glColor3fv(colors[a]); glVertex3fv(vertices[a]);
        glColor3fv(colors[b]); glVertex3fv(vertices[b]);
        glColor3fv(colors[c]); glVertex3fv(vertices[c]);
        glColor3fv(colors[d]); glVertex3fv(vertices[d]);
    glEnd();
}

void colorCube() {
    quad(0,3,2,1); quad(2,3,7,6); quad(0,4,7,3);
    quad(1,2,6,5); quad(4,5,6,7); quad(0,1,5,4);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    glRotatef(theta[0], 1.0, 0.0, 0.0);
    glRotatef(theta[1], 0.0, 1.0, 0.0);
    glRotatef(theta[2], 0.0, 0.0, 1.0);
    
    colorCube();
    glutSwapBuffers();
}

void spinCube() {
    theta[0] += 0.2; theta[1] += 0.2; theta[2] += 0.2;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutCreateWindow("Spinning Color Cube");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutIdleFunc(spinCube);
    glutMainLoop();
    return 0;
}