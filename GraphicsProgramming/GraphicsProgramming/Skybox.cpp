#include "Skybox.h"
#include "SOIL.h"

Skybox::Skybox()
{
    loadTexture();
}

void Skybox::loadTexture()
{
    frontSky = SOIL_load_OGL_texture(
        "gfx/Daylight Box_Front-G.png",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT
    );
    backSky = SOIL_load_OGL_texture(
        "gfx/Daylight Box_Back-G.png",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT
    );

    bottomSky = SOIL_load_OGL_texture(
        "gfx/Daylight Box_Bottom-G.png",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT
    );

    leftSky = SOIL_load_OGL_texture(
        "gfx/Daylight Box_Left-G.png",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT
    );

    rightSky = SOIL_load_OGL_texture(
        "gfx/Daylight Box_Right-G.png",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT
    );

    topSky = SOIL_load_OGL_texture(
        "gfx/Daylight Box_Top-G.png",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT
    );



    // IMPORTANT: prevents seams

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void Skybox::render(float x, float y, float z)
{
    float size = 50.0f;

    glPushMatrix();

    glTranslatef(x, y, z);

    glDepthMask(GL_FALSE);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    glEnable(GL_TEXTURE_2D);


    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);

    // Front
    glBindTexture(GL_TEXTURE_2D, frontSky);
    glTexCoord2f(0.25f, 0.6f); glVertex3f(-size, size, size);
    glTexCoord2f(0.50f, 0.6f); glVertex3f(size, size, size);
    glTexCoord2f(0.50f, 0.3f); glVertex3f(size, -size, size);
    glTexCoord2f(0.25f, 0.3f); glVertex3f(-size, -size, size);

    // Back
    glBindTexture(GL_TEXTURE_2D, backSky);
    glTexCoord2f(0.75f, 0.6f); glVertex3f(-size, size, -size);
    glTexCoord2f(1.00f, 0.6f); glVertex3f(size, size, -size);
    glTexCoord2f(1.00f, 0.3f); glVertex3f(size, -size, -size);
    glTexCoord2f(0.75f, 0.3f); glVertex3f(-size, -size, -size);

    // Left
    glBindTexture(GL_TEXTURE_2D, leftSky);
    glTexCoord2f(0.00f, 0.6f); glVertex3f(-size, size, -size);
    glTexCoord2f(0.25f, 0.6f); glVertex3f(-size, size, size);
    glTexCoord2f(0.25f, 0.3f); glVertex3f(-size, -size, size);
    glTexCoord2f(0.00f, 0.3f); glVertex3f(-size, -size, -size);

    // Right
    glBindTexture(GL_TEXTURE_2D, rightSky);
    glTexCoord2f(0.50f, 0.6f); glVertex3f(size, size, size);
    glTexCoord2f(0.75f, 0.6f); glVertex3f(size, size, -size);
    glTexCoord2f(0.75f, 0.3f); glVertex3f(size, -size, -size);
    glTexCoord2f(0.50f, 0.3f); glVertex3f(size, -size, size);

    // Top
    glBindTexture(GL_TEXTURE_2D, topSky);
    glTexCoord2f(0.25f, 1.0f); glVertex3f(-size, size, -size);
    glTexCoord2f(0.50f, 1.0f); glVertex3f(size, size, -size);
    glTexCoord2f(0.50f, 0.6f); glVertex3f(size, size, size);
    glTexCoord2f(0.25f, 0.6f); glVertex3f(-size, size, size);

    // Bottom
    glBindTexture(GL_TEXTURE_2D, bottomSky);
    glTexCoord2f(0.25f, 0.3f); glVertex3f(-size, -size, -size);
    glTexCoord2f(0.50f, 0.3f); glVertex3f(size, -size, -size);
    glTexCoord2f(0.50f, 0.0f); glVertex3f(size, -size, size);
    glTexCoord2f(0.25f, 0.0f); glVertex3f(-size, -size, size);

    glEnd();

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);

    glPopMatrix();
}