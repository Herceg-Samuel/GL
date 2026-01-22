#include <GL/glut.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

GLuint textureID;
float angle = 0.0f;

// Create a simple 64x64 checkerboard pattern as a raw texture
void createCheckerboardTexture() {
    GLubyte image[64][64][3];
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {
            GLubyte c = ((((i & 0x8) == 0) ^ ((j & 0x8) == 0))) * 255;
            image[i][j][0] = c; // R
            image[i][j][1] = c; // G
            image[i][j][2] = c; // B
        }
    }

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
    
    // Set texture parameters for wrapping and filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void drawFace(float x1, float y1, float z1, float x2, float y2, float z2, 
              float x3, float y3, float z3, float x4, float y4, float z4) {
    glBegin(GL_QUADS);
    // Map texture (s,t) to vertices (x,y,z)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, z1);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x2, y2, z2);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x3, y3, z3);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x4, y4, z4);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -5.0f);
    glRotatef(angle, 1.0f, 1.0f, 0.0f); // Spin on both X and Y axis

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Front Face
    drawFace(-1, -1,  1,  1, -1,  1,  1,  1,  1, -1,  1,  1);
    // Back Face
    drawFace(-1, -1, -1, -1,  1, -1,  1,  1, -1,  1, -1, -1);
    // Top Face
    drawFace(-1,  1, -1, -1,  1,  1,  1,  1,  1,  1,  1, -1);
    // Bottom Face
    drawFace(-1, -1, -1,  1, -1, -1,  1, -1,  1, -1, -1,  1);
    // Right Face
    drawFace( 1, -1, -1,  1,  1, -1,  1,  1,  1,  1, -1,  1);
    // Left Face
    drawFace(-1, -1, -1, -1, -1,  1, -1,  1,  1, -1,  1, -1);

    glDisable(GL_TEXTURE_2D);
    glutSwapBuffers();
}

void timer(int value) {
    angle += 2.0f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 10.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Animated Texture Cube");

    glEnable(GL_DEPTH_TEST);
    createCheckerboardTexture();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}