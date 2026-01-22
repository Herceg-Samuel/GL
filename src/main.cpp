#include <glad/glad.h>
#include <GLFW/glfw3.h>

float angle = 0.0;
bool rotateAboutFixedPoint = false;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (rotateAboutFixedPoint) {
        // Pivot point at (0.5, 0.5)
        glTranslatef(0.5, 0.5, 0.0);
        glRotatef(angle, 0, 0, 1);
        glTranslatef(-0.5, -0.5, 0.0);
    } else {
        // Pivot at Origin (0,0)
        glRotatef(angle, 0, 0, 1);
    }

    glBegin(GL_TRIANGLES);
        glColor3f(1.0, 0.0, 0.0); glVertex2f(-0.2, -0.2);
        glColor3f(0.0, 1.0, 0.0); glVertex2f(0.2, -0.2);
        glColor3f(0.0, 0.0, 1.0); glVertex2f(0.0, 0.2);
    glEnd();

    glutSwapBuffers();
}

void idle() {
    angle += 0.1; // Increase speed here
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Triangle Rotation");
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}