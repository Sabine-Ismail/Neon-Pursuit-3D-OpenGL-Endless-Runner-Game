//✿ SABINE ISMAIL ✿ 
#include<cstdio>
#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
  
//---------VARIABLE GLOBALE--------- :

//°❀⋆ ETOILES:

GLfloat x[100];
GLfloat y[100];
GLfloat z = -50.0;

//°❀⋆ ARGENTS:	
GLfloat argx[20];
GLfloat argz[20];
GLint score = 0;
GLint nbArg = 0;

char scoreText[50];
char vitesseA[50];

//°❀⋆ LANES:
GLfloat lanes[3] = { -2.5f, 0.0f, 2.5f };

//°❀⋆ RESPAWN:
GLfloat spawnZ = -150.0f;

//°❀⋆ ANIMATION:
GLfloat voitureX = 0.0f;

GLfloat roadOffset = 0.0f;
GLfloat roadOffset2 = 0.0f;

GLfloat rotation = 0.0f;

GLfloat vitesse = 0.3f;
GLfloat vit = 0.0f;


//°❀⋆ CAMERA:
GLfloat camx = 0.0;

//°❀⋆ Einstein Mode:
GLint einsteinMode = 0;
GLfloat timeFactor = 1.0f;
GLfloat distortion = 0.0f;//wahem basari basit

//---------FONCTION INIT---------:

//-- INITGL--
void initGL() {

	glEnable(GL_DEPTH_TEST);
	
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_LIGHTING); //Active le système d’éclairage global
	glEnable(GL_LIGHT0); //Active la source lumineuse numéro 0
		glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
	
   // LUMIERE
		GLfloat ambient[] = { 0.08, 0.08f, 0.12f, 1.0f };
		GLfloat diffuse[] = { 1.0f, 0.95f, 0.6f, 1.0f };
		GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };

		glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
		glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
		glLightfv(GL_LIGHT0, GL_SPECULAR, specular);

		glEnable(GL_COLOR_MATERIAL);
		glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
		glEnable(GL_NORMALIZE);

		GLfloat pos[] = { -10.0f, 30.0f, -50.0f, 1.0f };
		glLightfv(GL_LIGHT0, GL_POSITION, pos);

	//°❀⋆ ETOILES (RANDOM):
	for (int i = 0; i < 100; i++) {

		x[i] = -80 + rand() % 160;
		y[i] = 10 + rand() % 40;
	}
	
	//°❀⋆ ARGENTS (RANDOM):
	for (int i = 0; i < 20; i++) {

		int groupe = i / 6; // 6 arg
		int lanesIndex = groupe % 3; // kel lanes byetna2al bayneton
		argx[i] = lanes[lanesIndex];
		argz[i] = -i * 8.0f;
	}
}

//-- TIMER ANIMATION--
void Timer(int value) {
	glutPostRedisplay();
	glutTimerFunc(30, Timer, 0);
}

//--RESHAPE--
void reshape(GLsizei w, GLsizei h) {

	if (h == 0) h = 1;

	GLfloat aspect = (GLfloat)w / (GLfloat)h;

	glViewport(0, 0, w, h);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	// Projection Perspective 3D (fovy, aspect, zNear, zFar), par rapport à la position de l'œil de la caméra
	gluPerspective(100.0+vitesse*20.0f, aspect, 0.1, 100.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

}

//---------FONCTIONS DESSIN 3D---------:

//-- CERCLE (LUNE)--

void Cercle(float rayon) {
	int n = 100;
	glDisable(GL_LIGHTING);
	glBegin(GL_POLYGON);
	for (int i = 0; i < n; i++) {
		float angle = 2.0f * 3.14 * i / n;
		glVertex3f(rayon * cos(angle), rayon * sin(angle), 0.0f);
	}
	glEnd();
	glEnable(GL_LIGHTING);
}

//--ETOILES--

void etoiles() {
	glDisable(GL_LIGHTING);
	glBegin(GL_POINTS);
	glColor3f(1.0F, 1.0F, 1.0F);
	
	for (int i = 0; i < 100; i++) {
		
			glVertex3f(x[i], y[i], z);
	}
	glEnd();
	glEnable(GL_LIGHTING);
}

//--PAVES--
void paves(float x, float y, float z) {
	for (float i = 0.0; i <= 80.0; i += 0.6) {
		glPushMatrix();
		glTranslatef(x, y, z+ i);
		glColor3f(0.4f, 0.3f, 0.3f);
		glScalef(0.6f, 0.1f, 0.5f);
		glutSolidCube(1.0);
		glPopMatrix();
	}
}

//--LAMPE--
void lampe(float x, float y, float z) {     

	glPushMatrix();
	glTranslatef(x, y - 1.0, z);
	glColor3f(0.1f, 0.1f, 0.1f);
	glScalef(0.3f, 6.8f, 0.6f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x+0.6, y+2.0, z);
	glColor3f(0.1f, 0.1f, 0.1f);
	glScalef(1.3f, 0.4f, 0.4f);
	glutSolidCube(1.0);
	glPopMatrix();
	glEnable(GL_BLEND);
	glDisable(GL_LIGHTING);

	glPushMatrix();
	glTranslatef(x + 0.7, y + 1.8, z);
	glColor3f(1.0f, 0.95f, 0.5f);
	glScalef(1.3f, 0.4f, 0.4f);
	glutSolidSphere(0.3,20,20); // base/hauteur/slices/stacks
	glPopMatrix();
	
	glBegin(GL_TRIANGLES);
	glPushMatrix();
	glColor4f(1.0f, 0.95f, 0.4f, 0.6f);
	glVertex3f(x + 0.7f, y + 1.8f, z);

	glColor4f(1.0f, 1.0f, 0.6f, 0.0f);
	glVertex3f(x - 1.5f, y - 4.0f, z);

	glColor4f(1.0f, 1.0f, 0.7f, 0.0f);
	glVertex3f(x + 3.0f, y - 4.0f, z);

	glEnd();
	glPopMatrix();
	glEnable(GL_LIGHTING);
	glDisable(GL_BLEND);
}

//--ARBRES--
void arbre(float x,float y, float z) {

	glPushMatrix();
	glTranslatef(x,y+ 3.8, z);
	glColor3f(0.0f, 0.3f, 0.0f);
	glScalef(0.8f, 0.6f, 0.8f);
	glutSolidCube(1.0); 
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x, y+ 3.0, z);
	glColor3f(0.0f, 0.1f, 0.0f);
	glScalef(1.5f, 0.8f, 1.5f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x,y+ 2.0, z);
	glColor3f(0.0f, 0.3f, 0.0f);
	glScalef(2.0f, 0.8f, 2.0f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x, y+ 1.0, z);
	glColor3f(0.0f, 0.1f, 0.0f);
	glScalef(2.5f, 0.8f, 2.6f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x, y, z);
	glColor3f(0.35f, 0.13f, 0.05f);
	glutSolidCube(1.0);
	glPopMatrix();
}

//--FLEOURS--
void fleours(float x, float y, float z, float cx, float cy, float cz) {

	glPushMatrix();
	glTranslatef(x, y +0.5 , z);
	glColor3f(cx,cy, cz);
	glScalef(0.3f, 0.3f, 0.3f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x+0.3, y, z);
	glColor3f(0.0f, 0.1f, 0.0f);
	glScalef(0.2f, 0.3f, 0.3f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x, y, z);
	glColor3f(0.0f, 0.1f, 0.0f);
	glScalef(0.1f, 0.5f, 0.1f);
	glutSolidCube(1.0); 
	glPopMatrix();
}

//--PIERRES--
void pierres(float x, float y, float z) {

	glPushMatrix();
	glTranslatef(x - 0.5, y, z);
	glColor3f(0.3f, 0.3f, 0.3f);
	glScalef(0.4f, 0.4f, 0.4f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x+0.5, y, z);
	glColor3f(0.2f, 0.2f, 0.2f);
	glScalef(0.4f, 0.4f, 0.4f);
	glutSolidCube(1.0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x, y, z);
	glColor3f(0.1f, 0.1f, 0.1f);
	glScalef(0.7f, 0.7f, 0.7f);
	glutSolidCube(1.0);
	glPopMatrix();
}

//--ROUE--
void roue(float x, float y, float z) {
	glPushMatrix();
	glTranslatef(x, y, z);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	glRotatef(rotation, 0.0f, 0.0f,1.0f);
	
	glColor3f(0.0f, 0.0f, 0.0f);
	glutSolidTorus(0.12, 0.28, 20, 20);

	glColor3f(0.5f, 0.5f, 0.5f);

	//°❀⋆ 
	glBegin(GL_LINES);

	for (int i = 0; i < 360; i += 45) {
		float angle = 2.0* i * 3.14 / 180;
		glVertex3f(0, 0, 0);
		glVertex3f(cos(angle) * 0.2f,0.0f, sin(angle) * 0.2f);
	}

	glEnd();
	glPopMatrix();
}

//--ARGENT--
void argent(float x, float y, float z) {

	glPushMatrix();
	glTranslatef(x, y, z);
	glRotatef(rotation , 0.0f, 1.0f, 0.0f);
	glColor3f(1.0f, 0.85f, 0.0f);
	glutSolidTorus(0.12, 0.28, 20, 20);
	glPopMatrix();
}

//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||//

//--BATIMENTS--

void batiment(float x, float y, float z, float h) {

	glPushMatrix();
	glTranslatef(x, y + h / 2, z);
	glColor3f(0.0f, 0.0f, 0.3f);
	glScalef(4.0f, h, 4.0f);
	glutSolidCube(1.0);
	glPopMatrix();
	glDisable(GL_LIGHTING);
	//°❀⋆ FENETRES AVANT:
	for (float yy = 1; yy < h; yy += 1.5) {
		for (float xx = -1.2; xx <= 1.2; xx += 1.2) {

			glPushMatrix();
			glTranslatef(x + xx, y + yy, z + 2.05);
			glColor3f(1.0f, 1.0f, 0.3f);
			glScalef(0.4f, 0.4f, 0.1f);
			glutSolidCube(1.0);
			glPopMatrix();
		}
	} 

	//°❀⋆ FENETRES ARRIERE:
	for (float yy = 1; yy < h; yy += 1.5) {
		for (float xx = -1.2; xx <= 1.2; xx += 1.2) {

			glPushMatrix();
			glTranslatef(x + xx, y + yy, z - 2.05);
			glColor3f(1.0f, 1.0f, 0.3f);
			glScalef(0.4f, 0.4f, 0.1f);
			glutSolidCube(1.0);
			glPopMatrix();
		}
	}

	//°❀⋆ FENETRES DROITES:
	for (float yy = 1; yy < h; yy += 1.5) {
		for (float xx = -1.2; xx <= 1.2; xx += 1.2) {

			glPushMatrix();
			glTranslatef(x + 2.05, y + yy, z + xx);
			glColor3f(1.0f, 1.0f, 0.3f);
			glScalef(0.1f, 0.4f, 0.4f);
			glutSolidCube(1.0);
			glPopMatrix();
		}
	}

	//°❀⋆ FENETRES GAUCHES:
	for (float yy = 1; yy < h; yy += 1.5) {
		for (float xx = -1.2; xx <= 1.2; xx += 1.2) {

			glPushMatrix();
			glTranslatef(x - 2.05, y + yy, z + xx);
			glColor3f(1.0f, 1.0f, 0.3f);
			glScalef(0.1f, 0.4f, 0.4f);
			glutSolidCube(1.0);
			glPopMatrix();
		}
	}
	glEnable(GL_LIGHTING);
}

//--VOITURE ROUGE--

void VoitureRouge() {

	//°❀⋆ BASE:
	glColor3f(0.8f, 0.0f, 0.0f);
	glPushMatrix();
	glTranslatef(0.0f, 0.4f, 0.0f);
	glScalef(2.4f, 0.8f, 3.0f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ HAUT:
	glColor3f(0.9f, 0.1f, 0.1f);
	glPushMatrix();
	glTranslatef(0.0f, 1.0f, -0.2f);
	glScalef(2.0f, 1.5f, 1.5f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ FENETRES AVANT:
	glPushMatrix();
	glTranslatef(0.0f, 1.2f, -1.0f);
	glScalef(1.2f, 0.5f, 0.1f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ FENETRES ARRIERE:
	glColor3f(0.05f, 0.08f, 0.15f);

	glPushMatrix();
	glTranslatef(0.0f, 1.2f, 0.8f);
	glScalef(1.2f, 0.5f, 0.1f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ FENETRES DROITES:
	glPushMatrix();
	glTranslatef(1.1f, 1.3f, -0.1f);
	glScalef(0.0f, 0.5f, 1.0f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ FENETRES GAUCHES:
	glPushMatrix();
	glTranslatef(-1.1f, 1.3f, -0.1f);
	glScalef(0.0f, 0.5f, 1.2f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ LUMIERES AVANT:
	glColor3f(0.6f, 0.0f, 0.0f);

	glPushMatrix();
	glTranslatef(-0.6f, 0.5f, 1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.6f, 0.5f, 1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();

	//°❀⋆ LUMIERE ARRIERE:
	glColor3f(1.0f, 0.0f, 0.0f);

	glPushMatrix();
	glTranslatef(-0.6f, 0.2f, -1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();
	

	glPushMatrix();
	glTranslatef(0.6f, 0.2f, -1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();
}

//--VOITURE DE POLICE--
void VoiturePolice() {

	//°❀⋆ BASE:
	glColor3f(0.0f, 0.0f, 0.05f);

	glPushMatrix();
	glTranslatef(0.0f, 0.4f, 0.0f);
	glScalef(2.4f, 0.8f, 3.0f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ HAUT
	glColor3f(1.0f, 1.0f, 1.0f);

	glPushMatrix();
	glTranslatef(0.0f, 1.0f, -0.2f);
	glScalef(2.0f, 1.5f, 1.5f);
	glutSolidCube(1.0);
	glPopMatrix();

	//||°❀⋆ FENETRES ||
	glColor3f(0.05f, 0.08f, 0.15f);

	
	//°❀⋆ ARRIERE:
	glPushMatrix();
	glTranslatef(0.0f, 1.2f, 0.8f);
	glScalef(1.2f, 0.5f, 0.1f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ AVANT:
	glPushMatrix();
	glTranslatef(0.0f, 1.2f, -1.0f);
	glScalef(1.2f, 0.5f, 0.1f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ DROITE:
	glPushMatrix();
	glTranslatef(1.1f, 1.3f, -0.1f);
	glScalef(0.1f, 0.5f, 1.0f);
	glutSolidCube(1.0);
	glPopMatrix();

	//°❀⋆ GAUCHES:
	glPushMatrix();
	glTranslatef(-1.1f, 1.3f, -0.1f);
	glScalef(0.1f, 0.5f, 1.0f);
	glutSolidCube(1.0);
	glPopMatrix();


	//°❀⋆ LUMIERE HAUT:

	//°❀⋆ NOIRE:
	glPushMatrix();
	glTranslatef(0.0f, 2.0f, -0.2f);
	glColor3f(0.0f, 0.0f, 0.05f);
	glutSolidCube(0.3);
	glPopMatrix();

	//°❀⋆ BLEUE:
	glPushMatrix();
	glTranslatef(-0.3f, 2.0f, -0.2f);
	glColor3f(0.0f, 0.0f, 1.0f);
	glutSolidCube(0.3);
	glPopMatrix();

	//°❀⋆ ROUGE:
	glPushMatrix();
	glTranslatef(0.3f, 2.0f, -0.2f);
	glColor3f(1.0f, 0.0f, 0.0f);
	glutSolidCube(0.3);
	glPopMatrix();

	//°❀⋆ LUMIERE AVANT:
	glColor3f(0.6f, 0.0f, 0.0f);

	glPushMatrix();
	glTranslatef(-0.6f, 0.5f, 1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.6f, 0.5f, 1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();

	//°❀⋆ LUMIERE ARRIERE:
	glColor3f(1.0f, 0.0f, 0.0f);

	glPushMatrix();
	glTranslatef(-0.6f, 0.2f, -1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.6f, 0.2f, -1.7f);
	glutSolidSphere(0.12, 10, 10);
	glPopMatrix();
}

//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||//

//---------DISPLAY---------:

void display() {

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	//°❀⋆ EINSTEIN MODE:
	if (einsteinMode == 1) {
		timeFactor = 1.0f / (1.0f + vitesse * 0.5f);
		distortion = vitesse * 1.5f;
	}
	else
	{
		timeFactor = 1.0f;
		distortion = 0.0f;
	}

	//°❀⋆ CAMERA:

	camx = voitureX;


	gluLookAt(camx , 4.5f + distortion, 8.0f,
		camx, 1, -20,
		0, 1, 0);

	

	//°❀⋆ DESSINER SCORE/COINS/SPEED:
	
	sprintf_s(scoreText, sizeof(scoreText), "Score: %d  Coins: %d \n", score, nbArg);
	
	glColor3f(1.0F, 1.0F, 1.0F);
	glRasterPos3f(22.0f, 28.0f, -20.0f);

	for (int i = 0; scoreText[i] != '\0'; i++)
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, scoreText[i]);

	float v = vitesse * 100.0f; //*ੈ✩‧₊˚ NOUS L AGRANDISSONS POUR LE RENDRE PLUS CLAIR.


		sprintf_s(vitesseA, sizeof(vitesseA), "Speed:%.0f km/h", v);

		if (v > 200) sprintf_s(vitesseA, sizeof(vitesseA), "Speed:%.0f km/h \n EINSTEIN MODE ON !", v);

		GLfloat y = 26.0f;
	glColor3f(0.0f, 0.8f, 0.2f);
	glRasterPos3f(22.0f, y, -20.0f);

	for (int i = 0; vitesseA[i] != '\0'; i++) {
		if (vitesseA[i] == '\n') { 
			y -= 3.0f;
			glColor3f(0.7f, 0.0f, 0.0f);
			glRasterPos3f(22.0f, y, -20.0f);
		}
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, vitesseA[i]);
	}


	//°❀⋆ LUNE:
	
	glPushMatrix();
	glTranslatef(-8.9f, 30.5f, -50.0f);
	glColor3f(1.0f, 1.0f, 0.5f);
	Cercle(3.0f);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-8.0f, 30.5f, -49.0f);
	glColor3f(0.0f, 0.0f, 0.1f);
	Cercle(2.70f);
	glPopMatrix();

	//°❀⋆ ETOILES:

	glPushMatrix();
	etoiles();
	glPopMatrix();

	//°❀⋆ ROUTE VERTE DROITE:

	glColor3f(0.0f, 0.1f, 0.0f);

	glPushMatrix();
	glTranslatef(-12.5, -1, 0.0f);
	glScalef(15.0f, 0.1f, 130.0f);
	glutSolidCube(1);
	glPopMatrix();

	//°❀⋆ ROUTE VERTE GAUCHE:

	glColor3f(0.0f, 0.1f, 0.0f);

	glPushMatrix();
	glTranslatef(12.5f, -1.0f, 0.0f);
	glScalef(15.0f, 0.1f, 130.0f);
	glutSolidCube(1);
	glPopMatrix();

	//°❀⋆ PAVES:
	paves(4.3f, 0.001f, -50.0f );
	paves(-4.3f, 0.001f, -50.0f);

	//°❀⋆ ROUTE NOIRE:
	glColor3f(0.05f, 0.05f, 0.05f);

	glPushMatrix();
	glTranslatef(0.0f, -1.0f, 0.0f);
	glScalef(10.0f, 0.1f, 130.0f);
	glutSolidCube(1);
	glPopMatrix();

	//°❀⋆ LIGNES DE LA ROUE:
	glColor3f(1, 1, 1);

	//°❀⋆ GAUCHE:
	for (int i = -40; i < 40; i += 3) {

		glPushMatrix();

		glTranslatef(-1.6f, -0.100f, i + roadOffset);
		glScalef(0.2f, 0.01f, 1.5f);

		glutSolidCube(1);

		glPopMatrix();
	}

	//°❀⋆ DROITE:
	for (int i = -40; i < 40; i += 3) {

		glPushMatrix();

		glTranslatef(1.6f, -0.100f, i + roadOffset);
		glScalef(0.2f, 0.01f, 1.5f);

		glutSolidCube(1);

		glPopMatrix();
	}

	//°❀⋆ ARGENTS:

	for (int i = 0; i < 20; i++) {

		argent(argx[i],0.3f,argz[i] + vit - 5.0f);
	}


	//°❀⋆ VOITURE ROUGE:

	glPushMatrix();
	glTranslatef(voitureX, 0.0f, -5.0f);

	VoitureRouge();
	roue(-0.9f, -0.4f, 0.9f);
	roue(-0.9f, -0.4f, -0.9f);
	roue(0.9f, -0.4f, 0.9f);
	roue(0.9f, -0.4f, -0.9f);
	glPopMatrix();

  //°❀⋆ VOITURE DE POLICE:
	glPushMatrix();
	glTranslatef(voitureX, -0.3f, 0.0F +2.0f);

	VoiturePolice();

	roue(-0.9f, -0.4f, 0.9f);
	roue(-0.9f, -0.4f, -0.9f);
	roue(0.9f, -0.4f, 0.9f);
	roue(0.9f, -0.4f, -0.9f);
	glEnable(GL_BLEND);
	glDisable(GL_LIGHTING);

//°❀⋆ lumiere bleue:
	glBegin(GL_TRIANGLES);

	glColor4f(0.0f, 0.4f, 1.0f, 0.12f);
	glVertex3f(-0.3f, 2.0f, -0.2f);

	glColor4f(0.0f, 0.4f, 1.0f, 0.0f);
	glVertex3f(0.0f, -1.0f, -35.0f);

	glColor4f(0.0f, 0.4f, 1.0f, 0.0f);
	glVertex3f(-8.0f, -1.0f, -35.0f);

	glEnd();

	// °❀⋆ lumiere rouge:
	glBegin(GL_TRIANGLES);

	glColor4f(1.0f, 0.0f, 0.0f, 0.12f);
	glVertex3f(0.3f, 2.0f, -0.2f);

	glColor4f(1.0f, 0.0f, 0.0f, 0.0f);
	glVertex3f(0.0f, -1.0f, -35.0f);

	glColor4f(1.0f, 0.0f, 0.0f, 0.0f);
	glVertex3f(8.0f, -1.0f, -35.0f);

	glEnd();

	glEnable(GL_LIGHTING);
	glDisable(GL_BLEND);

	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
//°❀⋆ lumiere jaune ou blanche:
	glBegin(GL_TRIANGLES);

	glColor4f(1.0f, 1.0f, 1.0f, 0.1f);
	glVertex3f(-0.8f, 2.0f, -0.2f);

	glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
	glVertex3f(0.0f, -1.0f, -35.0f);

	glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
	glVertex3f(-12.0f, -1.0f, -35.0f);

	glEnd();

	glBegin(GL_TRIANGLES);

	glColor4f(1.0f, 1.0f, 1.0f, 0.1f);
	glVertex3f(0.8f, 2.0f, -0.2f);

	glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
	glVertex3f(0.0f, -1.0f, -35.0f);

	glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
	glVertex3f(12.0f, -1.0f, -35.0f);

	glEnd();

	glEnable(GL_LIGHTING);
	glDisable(GL_BLEND);
	glPopMatrix();

	//°❀⋆ ARBRES:
	for (float i = 2.5;i > -80.0;i -= 20.0) {
		arbre(9.0f, 0.0f, i + roadOffset2);
	}

	//°❀⋆ FLEOURS:

	fleours(5.0f, 0.7f, 0.99f, 1.0f, 0.75f, 0.8f);
	fleours(-7.0f, 0.5f, 0.5f, 1.0f, 0.4f, 0.7f);

	fleours(-8.0f, 0.7f, -15.99f, 0.95f, 0.6f, 0.7f);
	fleours(8.0f, 0.4f, -9.99f, 0.8f, 0.4f, 0.8f);

	fleours(7.0f, 0.7f, 4.99f, 1.0f, 0.4f, 0.8f);
	fleours(-6.0f, 0.7f, 5.99f, 0.8f, 0.4f, 0.0f);
	fleours(5.0f, 0.7f, 5.99f, 0.8f, 0.0f, 0.0f);

	//°❀⋆ PIERRES:
	pierres(7.0f, 1.0f, 7.0f);
	pierres(-7.0f, 1.0f, -18.0f);

	//°❀⋆ BATIMENTS:
	for (int i = -80; i < 40; i += 12) {

		batiment(14.0f, -1.0f, i + roadOffset2, 6);
		batiment(20.0f, -1.0f, i + roadOffset2, 9);

		batiment(-14.0f, -1.0f, i + roadOffset2, 7);
		batiment(-20.0f, -1.0f, i + roadOffset2, 11);
	}

	//°❀⋆ LAMPES:
	for (float i = 6.0f;i > -100.0f;i -= 10.0f) {
	lampe(-4.5f, 4.0f, i + roadOffset2);
}


	glutSwapBuffers();

	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||//
	
	for (int i = 0;i < 20;i++) {
		if (voitureX > argx[i] - 1 &&
			voitureX < argx[i] + 1 &&
		vit + argz[i] < 1.5 &&
		 vit + argz[i] > -1.5) {
			argz[i] -= 240.0f; 
			score += 10;
			nbArg++;
		}
	}

	//°❀⋆ ANIMATIONS UPDATE:
	float vitesseE = vitesse * timeFactor;
	vit += vitesseE;
	roadOffset2 += vitesseE;
	roadOffset += vitesseE;
	vitesse += 0.0005f;
	if (roadOffset > 3) roadOffset = 0;
	if (roadOffset2 > 40) roadOffset2 -= 40;
	if (vit > 100) vit -= 100;
	rotation += vitesse;

}

//---------CONTROLE---------:
void special(int touche, int x, int y) {

	float accel = 0.05f;
	if (touche == GLUT_KEY_UP) {
		vitesse += accel; //*✩‧₊˚ Einstein effect 
		einsteinMode = 1;
	}
	if (touche == GLUT_KEY_DOWN) {
		vitesse -= accel; //*✩‧₊˚ Einstein effect 
		if (vitesse < 0.3f) vitesse = 0.3f;
		einsteinMode = 0;
	}
	if (touche == GLUT_KEY_LEFT)voitureX -= 0.5f;

	if (touche == GLUT_KEY_RIGHT) voitureX += 0.5f;

	if (voitureX >= 3.0f) voitureX = 3.0f;
	if (voitureX < -3.0f) voitureX = -3.0f;
	 
}

//---------MAIN---------:

int main(int argc, char** argv) {
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(900, 600);
	glutCreateWindow("NEON PURSUIT - 3D OpenGL ");
	glutInitWindowPosition(50, 50);
	srand(time(NULL));
	initGL();
	glutTimerFunc(0, Timer, 0);
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutSpecialFunc(special);
	glutMainLoop();
	return 0;
}