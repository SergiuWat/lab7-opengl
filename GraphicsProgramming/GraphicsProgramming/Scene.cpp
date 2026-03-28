#include "Scene.h"

// Scene constructor, initilises OpenGL
// You should add further variables to need initilised.
Scene::Scene(Input *in)
{
	// Store pointer for input class
	input = in;
	initialiseOpenGL();

	// Other OpenGL / render setting should be applied here.
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	transparentCheckedTexture = SOIL_load_OGL_texture(
		"gfx/transparentChecked.png",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT);
	glBindTexture(GL_TEXTURE_2D, transparentCheckedTexture);

	transparentCrateTexture = SOIL_load_OGL_texture(
		"gfx/transparentCrate.png",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_NTSC_SAFE_RGB | SOIL_FLAG_COMPRESS_TO_DXT);
	glBindTexture(GL_TEXTURE_2D, transparentCrateTexture);
	glutSetCursor(GLUT_CURSOR_NONE);
	skybox.loadTexture();
	// Initialise scene variables
	
}

void Scene::handleInput(float dt)
{
	if (input->isKeyDown('w')) {
		camera.moveForward(dt);
	}
	if (input->isKeyDown('s')) {
		camera.moveBackward(dt);
	}
	if (input->isKeyDown('a')) {
		camera.moveLeft(dt);
	}
	if (input->isKeyDown('d')) {
		camera.moveRight(dt);
	}
	if (input->isKeyDown('q')) {
		camera.rotateLeft(dt);
	}
	if (input->isKeyDown('e')) {
		camera.rotateRight(dt);
	}
	if (input->isKeyDown('r')) {
		camera.rotateUp(dt);
	}
	if (input->isKeyDown('f')) {
		camera.rotateDown(dt);
	}

	camera.mouseRotateXY(input->getMouseX(), input->getMouseY(), width, height);

	glutWarpPointer(width / 2.f, height / 2.f);
}

void Scene::update(float dt)
{
	// update scene related variables.
	rotation += speed * dt;
	// Calculate FPS for output
	calculateFPS();
	camera.Update();
}

void Scene::render() {
	//glDisable(GL_DEPTH_TEST);
	// Clear Color and Depth Buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

	// Reset transformations
	glLoadIdentity();
	// Set the camera
	gluLookAt(camera.getPosition().x, camera.getPosition().y, camera.getPosition().z, camera.getLookAt().x, camera.getLookAt().y, camera.getLookAt().z, camera.getUp().x, camera.getUp().y, camera.getUp().z);
	skybox.render(
		camera.getPosition().x,
		camera.getPosition().y,
		camera.getPosition().z
	);
	// Render geometry/scene here -------------------------------------
	

	//glBegin(GL_TRIANGLES);

	//glColor3f(1, 0, 0);
	//glVertex3f(1.f, 1.f, -0.5f);
	//glVertex3f(1.5f, 1.5f, -0.5f);
	//glVertex3f(2.f, 1.f, -0.5f);

	//glEnd();

	//glRotatef(50, 1, 0, 0);
	//glBegin(GL_TRIANGLES);

	//glColor3f(0, 0, 1);
	//glVertex3f(0.8f, 1.25f, 0.f);
	//glVertex3f(1.7f, 1.15f, 0.f);
	//glVertex3f(2.25f, 1.35f, 0.f);

	//glEnd();

	//glBegin(GL_QUADS);
	//glColor4f(1.f, 0.56f, 0.f, 1.f);
	//glVertex3f(1.f, 1.f, 0.f);
	//glVertex3f(1.f, 2.f, 0.f);
	//glVertex3f(2.f, 2.f, 0.f);
	//glVertex3f(2.f, 1.f, 0.f);


	//glEnd();
	//glEnable(GL_BLEND);

	//glBegin(GL_QUADS);
	//glColor4f(0.4f, 0.f, 1.f, 1.f);
	//glVertex3f(1.6f, 0.3f, 0.f);
	//glVertex3f(1.6f, 1.6f, 0.f);
	//glColor4f(0.f, 0.56f, 1.f, 0.25f);
	//glVertex3f(2.6f, 1.6f, 0.f);
	//glVertex3f(2.6f, 0.3f, 0.f);


	//glEnd();


	//glBegin(GL_QUADS);
	//glColor3f(1.f, 0.56f, 0.f);
	//glVertex3f(1.f, 1.f, -0.5f);
	//glVertex3f(1.f, 2.f, -0.5f);
	//glVertex3f(2.f, 2.f, -0.5f);
	//glVertex3f(2.f, 1.f, -0.5f);
	//glEnd();
	//glPushMatrix();
	//glTranslatef(0, 0, -1);
	//RenderCube();
	//glPopMatrix();
	//glBegin(GL_QUADS);
	//glColor4f(0.2f, 0.4f, 1.0f, 0.25f); // blue + transparent
	//glVertex3f(1.2f, 0.5f, 0.f);
	//glVertex3f(1.2f, 2.2f, 0.f);
	//glVertex3f(2.8f, 2.2f, 0.f);
	//glVertex3f(2.8f, 0.5f, 0.f);
	//glEnd();
	//RenderCube();

	//glPushMatrix();
	//glTranslatef(0, 0, -2);
	//RenderCube();
	//glPopMatrix();
	//glBindTexture(GL_TEXTURE_2D, transparentCheckedTexture);
	//glEnable(GL_TEXTURE_2D);

	//glBegin(GL_QUADS);

	//glColor4f(1, 1, 1, 1);

	//glTexCoord2f(0, 0); glVertex3f(-2, -2, -1);
	//glTexCoord2f(1, 0); glVertex3f(2, -2, -1);
	//glTexCoord2f(1, 1); glVertex3f(2, 2, -1);
	//glTexCoord2f(0, 1); glVertex3f(-2, 2, -1);

	//glEnd();

	//glBindTexture(GL_TEXTURE_2D, transparentCrateTexture);

	//glBegin(GL_QUADS);

	//glColor4f(1, 1, 1, 1);

	//glTexCoord2f(0, 0); glVertex3f(-1, -1, 0);
	//glTexCoord2f(1, 0); glVertex3f(1, -1, 0);
	//glTexCoord2f(1, 1); glVertex3f(1, 1, 0);
	//glTexCoord2f(0, 1); glVertex3f(-1, 1, 0);

	//glEnd();
	glBegin(GL_TRIANGLES);
	glColor3f(1, 0, 0);
	glVertex3f(-1, -1, -2);
	glVertex3f(1, -1, -2);
	glVertex3f(0, 1, -2);
	glEnd();


	// End render geometry --------------------------------------

	// Render text, should be last object rendered.
	renderTextOutput();
	
	// Swap buffers, after all objects are rendered.
	glutSwapBuffers();
}

void Scene::RenderCube()
{
	glRotatef(rotation, 0, 1, 0);
	glBegin(GL_QUADS);
	{
		// front face

		glColor3f(1.0f, 0.0f, 0.0f);
		glNormal3f(0.0f, 0.0f, 1.0f);
		glVertex3f(-0.5f, 0.5f, 0.5f);
		glNormal3f(0.0f, 0.0f, 1.0f);
		glVertex3f(0.5f, 0.5f, 0.5f);
		glNormal3f(0.0f, 0.0f, 1.0f);
		glVertex3f(0.5f, -0.5f, 0.5f);
		glNormal3f(0.0f, 0.0f, 1.0f);
		glVertex3f(-0.5f, -0.5f, 0.5f);

		// right face

		glColor3f(0.0f, 1.0f, 0.0f);
		glNormal3f(1.0f, 0.0f, 0.0f);
		glVertex3f(0.5f, 0.5f, 0.5f);
		glNormal3f(1.0f, 0.0f, 0.0f);
		glVertex3f(0.5f, 0.5f, -0.5f);
		glNormal3f(1.0f, 0.0f, 0.0f);
		glVertex3f(0.5f, -0.5f, -0.5f);
		glNormal3f(1.0f, 0.0f, 0.0f);
		glVertex3f(0.5f, -0.5f, 0.5f);

		// buttom face

		glColor3f(0.0f, 0.0f, 1.0f);
		glNormal3f(0.0f, -1.0f, 0.0f);
		glVertex3f(0.5f, -0.5f, 0.5f);
		glNormal3f(0.0f, -1.0f, 0.0f);
		glVertex3f(0.5f, -0.5f, -0.5f);
		glNormal3f(0.0f, -1.0f, 0.0f);
		glVertex3f(-0.5f, -0.5f, -0.5f);
		glNormal3f(0.0f, -1.0f, 0.0f);
		glVertex3f(-0.5f, -0.5f, 0.5f);

		glColor3f(1.0f, 1.0f, 0.0f);
		glNormal3f(0.0f, 0.0f, -1.0f);
		glVertex3f(0.5f, 0.5f, -0.5f);
		glNormal3f(0.0f, 0.0f, -1.0f);
		glVertex3f(-0.5f, 0.5f, -0.5f);
		glNormal3f(0.0f, 0.0f, -1.0f);
		glVertex3f(-0.5f, -0.5f, -0.5f);
		glNormal3f(0.0f, 0.0f, -1.0f);
		glVertex3f(0.5f, -0.5f, -0.5f);

		// left face 

		glColor3f(1.0f, 0.0f, 1.0f);
		glNormal3f(-1.0f, 0.0f, 0.0f);
		glVertex3f(-0.5f, 0.5f, -0.5f);
		glNormal3f(-1.0f, 0.0f, 0.0f);
		glVertex3f(-0.5f, 0.5f, 0.5f);
		glNormal3f(-1.0f, 0.0f, 0.0f);
		glVertex3f(-0.5f, -0.5f, 0.5f);
		glNormal3f(-1.0f, 0.0f, 0.0f);
		glVertex3f(-0.5f, -0.5f, -0.5f);

		// top face 

		glColor3f(0.0f, 1.0f, 1.0f);
		glNormal3f(0.0f, 1.0f, 0.0f);
		glVertex3f(-0.5f, 0.5f, -0.5f);
		glNormal3f(0.0f, 1.0f, 0.0f);
		glVertex3f(0.5f, 0.5f, -0.5f);
		glNormal3f(0.0f, 1.0f, 0.0f);
		glVertex3f(0.5f, 0.5f, 0.5f);
		glNormal3f(0.0f, 1.0f, 0.0f);
		glVertex3f(-0.5f, 0.5f, 0.5f);
	}glEnd();


}

void Scene::initialiseOpenGL()
{
	//OpenGL settings
	glShadeModel(GL_SMOOTH);							// Enable Smooth Shading
	glClearColor(0.39f, 0.58f, 93.0f, 1.0f);			// Cornflour Blue Background
	glClearDepth(1.0f);									// Depth Buffer Setup
	glClearStencil(0);									// Clear stencil buffer
	glEnable(GL_DEPTH_TEST);							// Enables Depth Testing
	glDepthFunc(GL_LEQUAL);								// The Type Of Depth Testing To Do
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);	// Really Nice Perspective Calculations
	glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1);
	glEnable(GL_BLEND);

	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);	// Blending function
}

// Handles the resize of the window. If the window changes size the perspective matrix requires re-calculation to match new window size.
void Scene::resize(int w, int h) 
{
	width = w;
	height = h;
	// Prevent a divide by zero, when window is too short
	// (you cant make a window of zero width).
	if (h == 0)
		h = 1;

	float ratio = (float)w / (float)h;
	fov = 45.0f;
	nearPlane = 0.1f;
	farPlane = 100.0f;

	// Use the Projection Matrix
	glMatrixMode(GL_PROJECTION);

	// Reset Matrix
	glLoadIdentity();

	// Set the viewport to be the entire window
	glViewport(0, 0, w, h);

	// Set the correct perspective.
	gluPerspective(fov, ratio, nearPlane, farPlane);

	// Get Back to the Modelview
	glMatrixMode(GL_MODELVIEW);
}

// Calculates FPS
void Scene::calculateFPS()
{
	frame++;
	time = glutGet(GLUT_ELAPSED_TIME);

	if (time - timebase > 1000) {
		sprintf_s(fps, "FPS: %4.2f", frame*1000.0 / (time - timebase));
		timebase = time;
		frame = 0;
	}
}

// Compiles standard output text including FPS and current mouse position.
void Scene::renderTextOutput()
{
	// Render current mouse position and frames per second.
	sprintf_s(mouseText, "Mouse: %i, %i", input->getMouseX(), input->getMouseY());
	displayText(-1.f, 0.96f, 1.f, 0.f, 0.f, mouseText);
	displayText(-1.f, 0.90f, 1.f, 0.f, 0.f, fps);
}

// Renders text to screen. Must be called last in render function (before swap buffers)
void Scene::displayText(float x, float y, float r, float g, float b, char* string) {
	// Get Lenth of string
	int j = strlen(string);

	// Swap to 2D rendering
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-1.0, 1.0, -1.0, 1.0, 5, 100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	// Orthographic lookAt (along the z-axis).
	gluLookAt(0.0f, 0.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

	// Set text colour and position.
	glColor3f(r, g, b);
	glRasterPos2f(x, y);
	// Render text.
	for (int i = 0; i < j; i++) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, string[i]);
	}
	// Reset colour to white.
	glColor3f(1.f, 1.f, 1.f);

	// Swap back to 3D rendering.
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(fov, ((float)width/(float)height), nearPlane, farPlane);
	glMatrixMode(GL_MODELVIEW);
}
