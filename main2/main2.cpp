#include <glad/glad.h>
#include <GLFW/glfw3.h>

float rotationX = 0.0f, rotationY = 0.0f;
unsigned int textureID;

// Generates a 64x64 checkerboard texture pattern
void generateTexture() {
    GLubyte image[64][64][3];
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {
            GLubyte c = ((((i & 0x8) == 0) ^ ((j & 0x8) == 0))) * 255;
            image[i][j][0] = c; image[i][j][1] = c; image[i][j][2] = c;
        }
    }
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void drawTexturedFace(float x, float y, float z, float nx, float ny, float nz) {
    // This is a helper to draw one face of the cube with texture coordinates
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.3f + x, -0.3f + y, 0.3f + z);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( 0.3f + x, -0.3f + y, 0.3f + z);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( 0.3f + x,  0.3f + y, 0.3f + z);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.3f + x,  0.3f + y, 0.3f + z);
    glEnd();
}

int main() {
    if (!glfwInit()) return -1;
    GLFWwindow* window = glfwCreateWindow(800, 600, "Textured Cube", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D); 
    generateTexture();

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLoadIdentity();

        glRotatef(rotationX, 1.0f, 0.0f, 0.0f);
        glRotatef(rotationY, 0.0f, 1.0f, 0.0f);

        glBindTexture(GL_TEXTURE_2D, textureID);
        
        // Draw 6 faces (Simplified for example)
        glPushMatrix();
        for(int i=0; i<6; i++) {
            glRotatef(90.0f, 0, 1, 0); 
            drawTexturedFace(0,0,0, 0,0,1);
        }
        glPopMatrix();

        rotationX += 0.3f; rotationY += 0.3f;

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}