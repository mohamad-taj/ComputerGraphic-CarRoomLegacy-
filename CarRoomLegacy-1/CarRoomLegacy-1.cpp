#include <windows.h>
#include <gl.h>
#include <glu.h>
#include <cmath>
#include <GL/glu.h>
#define STB_IMAGE_IMPLEMENTATION
#include "C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/include/stb_image.h"
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <assimp/Importer.hpp>


LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
HDC hDC = NULL;
HGLRC hRC = NULL;
HWND hWnd = NULL;
HINSTANCE hInst;
bool keys[256];
bool active = true;
float pitch = 0.0f;
float camX = 0.0f, camY = 5.0f, camZ = 60.0f;
float yaw = -90.0f;
float glassOffset = 0.0f;
float doorOpen = 0.0f;
float doorOffset = 0.0f;
float doorAngles[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
bool isDoorOpen[4] = { false, false, false, false };
bool isOpening = false;
bool isClosing = false;
bool isNight = false;


bool isInsideCar = false;  
float carXX = 0.0f, carZZ = 0.0f; 
float MainCarAngle = 0.0f;     
float carSpeed = 0.0f;     


//--+--//
float carX[4] = { 29.0f, 29.0f, -29.0f, -29.0f };
float carZ[4] = { -37.0f, 22.0f, -37.0f, 22.0f };
float carAngle[4] = { 90.0f, 90.0f, 90.0f, 90.0f };
int currentCarID = -1;
GLuint tex_floor[4], tex_grass, tex_asphalt;
GLuint tex_sign, tex_wood_office, tex_pc_screen, tex_wall_car, tex_sky , tex_wall , tex_ceiling, tex_building , tex_door_logo;
GLuint tex_tire;
GLuint tex_glass;
GLuint tex_interior;
GLuint tex_metal;
GLuint tex_headlight;
GLuint tex_taillight;
GLuint tex_steering;
GLuint tex_dashboard;
GLuint tex_car_body;

class TextureLoader {
public:
    static GLuint Load(const char* path) {
        int w, h, ch;
        stbi_set_flip_vertically_on_load(true);
        unsigned char* data = stbi_load(path, &w, &h, &ch, 0);

        if (data) {
            GLuint id;
            glGenTextures(1, &id);
            glBindTexture(GL_TEXTURE_2D, id);

            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

            GLint format = (ch == 4) ? GL_RGBA : GL_RGB;

            glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

            stbi_image_free(data);
            return id;
        }
        return 0;
    }
};

int InitGL(GLvoid) {
    glShadeModel(GL_SMOOTH);
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    tex_floor[0] = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/floor_sport.jpg");
    tex_floor[1] = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/floor_family.jpg");
    tex_floor[2] = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/floor_classic.jpg");
    tex_floor[3] = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/floor_suv.jpg");
    tex_grass = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/grass.jpg");
    tex_asphalt = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/asphalt.jpg");
    tex_sign = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/logo.jpg");
    tex_sky = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/sky.jpg");
    tex_wall = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/wall.png");
    tex_ceiling = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/ceiling.png");
    tex_building = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/building.jpg");
    tex_door_logo = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/doorr.jpg");
    tex_tire= TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/texture/tire.png");
    tex_glass = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/glass.png");
    tex_interior = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/interior.jpg");
    tex_metal = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/metal.png");
    tex_headlight = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/headlight.jpg");
    tex_taillight = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/taillight.png");
    tex_steering = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/steering.jpg");
    tex_dashboard = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/dashboard.png");
    tex_car_body = TextureLoader::Load("C:/Users/Dana/Desktop/coumputer Gra/CarRoomLegacy-1/textures/wall.png");
    if (tex_floor[0] == 0) {
        MessageBox(NULL, L"فشل تحميل الصورة! تأكد من المسار", L"خطأ", MB_OK);
    }
    return TRUE;
}

void DrawCustomTorus(float innerRadius, float outerRadius, int sides, int rings) {
    float phi, theta, x, y, z;
    for (int i = 0; i < rings; i++) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= sides; j++) {
            for (int k = 1; k >= 0; k--) {
                phi = 2.0f * 3.14159f * (i + k) / rings;
                theta = 2.0f * 3.14159f * j / sides;

                x = (outerRadius + innerRadius * cos(theta)) * cos(phi);
                y = (outerRadius + innerRadius * cos(theta)) * sin(phi);
                z = innerRadius * sin(theta);

                glNormal3f(cos(theta) * cos(phi), cos(theta) * sin(phi), sin(theta));
                glVertex3f(x, y, z);
            }
        }
        glEnd();
    }
}

void DrawCustomCube() {
    glBegin(GL_QUADS);
    // Front
    glVertex3f(-0.5f, -0.5f, 0.5f); glVertex3f(0.5f, -0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f); glVertex3f(-0.5f, 0.5f, 0.5f);
    // Back
    glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f); glVertex3f(0.5f, -0.5f, -0.5f);
    // Top
    glVertex3f(-0.5f, 0.5f, -0.5f); glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f); glVertex3f(0.5f, 0.5f, -0.5f);
    // Bottom
    glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f); glVertex3f(-0.5f, -0.5f, 0.5f);
    // Right
    glVertex3f(0.5f, -0.5f, -0.5f); glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f); glVertex3f(0.5f, -0.5f, 0.5f);
    // Left
    glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glEnd();
}

void DrawMainCar(float r, float g, float b) {
    glPushMatrix();

    
    GLfloat mat_specular[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    GLfloat mat_shininess[] = { 90.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

    GLUquadric* quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    //  الهيكل الرئيسي التحتاني 
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_car_body);
    glColor3f(r, g, b);

    glPushMatrix();
    glTranslatef(0.0f, 0.4f, 0.0f);
    glScalef(1.8f, 0.6f, 3.6f);
    DrawCustomCube();
    glPopMatrix();

    //الكابينة العلوية 
    glPushMatrix();
    glTranslatef(0.0f, 1.15f, 0.0f);
    glScalef(1.6f, 0.9f, 2.4f);
    DrawCustomCube();
    glPopMatrix();

    // غطا المحرك 
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.6f, 0.8f);
    glTexCoord2f(0, 0); glVertex3f(-0.85f, 0.75f, 1.8f);
    glTexCoord2f(1, 0); glVertex3f(0.85f, 0.75f, 1.8f);
    glTexCoord2f(1, 1); glVertex3f(0.85f, 0.45f, 0.8f);
    glTexCoord2f(0, 1); glVertex3f(-0.85f, 0.45f, 0.8f);
    glEnd();

    // الصندوق 
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.4f, -0.9f);
    glTexCoord2f(0, 0); glVertex3f(-0.85f, 0.75f, -1.2f);
    glTexCoord2f(1, 0); glVertex3f(0.85f, 0.75f, -1.2f);
    glTexCoord2f(1, 1); glVertex3f(0.85f, 1.15f, -1.8f);
    glTexCoord2f(0, 1); glVertex3f(-0.85f, 1.15f, -1.8f);
    glEnd();

    // شبابيك
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, tex_glass);
    glColor4f(0.6f, 0.85f, 0.95f, 0.3f);

    //  بلور امامي
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.8f, 0.6f);
    glTexCoord2f(0, 0); glVertex3f(-0.78f, 1.6f, 0.6f);
    glTexCoord2f(1, 0); glVertex3f(0.78f, 1.6f, 0.6f);
    glTexCoord2f(1, 1); glVertex3f(0.82f, 0.76f, 1.75f);
    glTexCoord2f(0, 1); glVertex3f(-0.82f, 0.76f, 1.75f);
    glEnd();

    // وراني
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.7f, -0.7f);
    glTexCoord2f(0, 0); glVertex3f(-0.78f, 1.6f, -0.6f);
    glTexCoord2f(1, 0); glVertex3f(0.78f, 1.6f, -0.6f);
    glTexCoord2f(1, 1); glVertex3f(0.82f, 1.16f, -1.75f);
    glTexCoord2f(0, 1); glVertex3f(-0.82f, 1.16f, -1.75f);
    glEnd();

    // النوافذ  - يمين أمامي
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(0.81f, 1.5f, 0.5f);
    glTexCoord2f(1, 0); glVertex3f(0.81f, 1.5f, -0.3f);
    glTexCoord2f(1, 1); glVertex3f(0.81f, 0.75f, -0.3f);
    glTexCoord2f(0, 1); glVertex3f(0.81f, 0.75f, 0.5f);
    glEnd();

    // النوافذ الجانبية - يمين خلفي
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(0.81f, 1.5f, -0.35f);
    glTexCoord2f(1, 0); glVertex3f(0.81f, 1.5f, -1.15f);
    glTexCoord2f(1, 1); glVertex3f(0.81f, 0.75f, -1.0f);
    glTexCoord2f(0, 1); glVertex3f(0.81f, 0.75f, -0.35f);
    glEnd();

    // النوافذ الجانبية - يسار أمامي
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(-0.81f, 1.5f, -0.3f);
    glTexCoord2f(1, 0); glVertex3f(-0.81f, 1.5f, 0.5f);
    glTexCoord2f(1, 1); glVertex3f(-0.81f, 0.75f, 0.5f);
    glTexCoord2f(0, 1); glVertex3f(-0.81f, 0.75f, -0.3f);
    glEnd();

    // النوافذ الجانبية - يسار خلفي
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(-0.81f, 1.5f, -1.15f);
    glTexCoord2f(1, 0); glVertex3f(-0.81f, 1.5f, -0.35f);
    glTexCoord2f(1, 1); glVertex3f(-0.81f, 0.75f, -0.35f);
    glTexCoord2f(0, 1); glVertex3f(-0.81f, 0.75f, -1.0f);
    glEnd();

    glDisable(GL_BLEND);
    glColor3f(r, g, b);

    // ========== 6. خطوط الأبواب ==========
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glColor3f(0.05f, 0.05f, 0.05f);
    glLineWidth(3.0f);

    // خطوط الباب الأمامي اليمين
    glBegin(GL_LINE_LOOP);
    glVertex3f(0.91f, 0.72f, 0.5f);
    glVertex3f(0.91f, 0.72f, -0.32f);
    glVertex3f(0.91f, 1.52f, -0.32f);
    glVertex3f(0.91f, 1.52f, 0.5f);
    glEnd();

    // خطوط الباب الخلفي اليمين
    glBegin(GL_LINE_LOOP);
    glVertex3f(0.91f, 0.72f, -0.37f);
    glVertex3f(0.91f, 0.72f, -1.17f);
    glVertex3f(0.91f, 1.52f, -1.02f);
    glVertex3f(0.91f, 1.52f, -0.37f);
    glEnd();

    // خطوط الباب الأمامي اليسار
    glBegin(GL_LINE_LOOP);
    glVertex3f(-0.91f, 0.72f, -0.32f);
    glVertex3f(-0.91f, 0.72f, 0.5f);
    glVertex3f(-0.91f, 1.52f, 0.5f);
    glVertex3f(-0.91f, 1.52f, -0.32f);
    glEnd();

    // خطوط الباب الخلفي اليسار
    glBegin(GL_LINE_LOOP);
    glVertex3f(-0.91f, 0.72f, -1.17f);
    glVertex3f(-0.91f, 0.72f, -0.37f);
    glVertex3f(-0.91f, 1.52f, -0.37f);
    glVertex3f(-0.91f, 1.52f, -1.02f);
    glEnd();

    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    // ========== 7. مقابض الأبواب ==========
    glBindTexture(GL_TEXTURE_2D, tex_metal);
    glColor3f(0.4f, 0.4f, 0.45f);

    float doorHandles[4][3] = {
        {0.93f, 1.0f, 0.3f},   // أمامي يمين
        {0.93f, 1.0f, -0.7f},  // خلفي يمين
        {-0.93f, 1.0f, 0.3f},  // أمامي يسار
        {-0.93f, 1.0f, -0.7f}  // خلفي يسار
    };

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(doorHandles[i][0], doorHandles[i][1], doorHandles[i][2]);
        glScalef(0.04f, 0.06f, 0.18f);
        DrawCustomCube();
        glPopMatrix();
    }

    // ========== 8. العجلات الأربعة ==========
    float wheelPositions[4][3] = {
        {0.85f, 0.3f, 1.3f},   // أمامي يمين
        {-0.85f, 0.3f, 1.3f},  // أمامي يسار
        {0.85f, 0.3f, -1.3f},  // خلفي يمين
        {-0.85f, 0.3f, -1.3f}  // خلفي يسار
    };

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelPositions[i][0], wheelPositions[i][1], wheelPositions[i][2]);

        // الإطار الأسود
        glBindTexture(GL_TEXTURE_2D, tex_tire);
        glColor3f(0.08f, 0.08f, 0.08f);

        glPushMatrix();
        glRotatef(90, 0, 1, 0);
        gluCylinder(quad, 0.38f, 0.38f, 0.22f, 25, 2);
        gluDisk(quad, 0, 0.38f, 25, 2);
        glTranslatef(0, 0, 0.22f);
        gluDisk(quad, 0, 0.38f, 25, 2);
        glPopMatrix();

        // الجنط المعدني
        glBindTexture(GL_TEXTURE_2D, tex_metal);
        glColor3f(0.7f, 0.7f, 0.75f);

        float rimOffset = (wheelPositions[i][0] > 0) ? 0.23f : -0.23f;
        glPushMatrix();
        glTranslatef(rimOffset, 0, 0);
        glRotatef(90, 0, 1, 0);
        gluDisk(quad, 0.06f, 0.32f, 25, 1);

        // تفاصيل الجنط - الأذرع
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.55f, 0.55f, 0.6f);
        for (int j = 0; j < 5; j++) {
            glPushMatrix();
            glRotatef(j * 72.0f, 0, 0, 1);
            glBegin(GL_QUADS);
            glVertex3f(0.07f, -0.035f, 0.01f);
            glVertex3f(0.31f, -0.03f, 0.01f);
            glVertex3f(0.31f, 0.03f, 0.01f);
            glVertex3f(0.07f, 0.035f, 0.01f);
            glEnd();
            glPopMatrix();
        }

        // المركز اللامع
        glColor3f(0.8f, 0.8f, 0.85f);
        gluDisk(quad, 0, 0.06f, 20, 1);
        glPopMatrix();

        glPopMatrix();
        glEnable(GL_TEXTURE_2D);
    }

    // ========== 9. الأضواء الأمامية ==========
    glBindTexture(GL_TEXTURE_2D, tex_headlight);
    GLfloat emission[] = { 0.4f, 0.4f, 0.35f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, emission);
    glColor3f(1.0f, 1.0f, 0.92f);

    glPushMatrix();
    glTranslatef(0.6f, 0.55f, 1.92f);
    gluSphere(quad, 0.15f, 20, 20);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.6f, 0.55f, 1.92f);
    gluSphere(quad, 0.15f, 20, 20);
    glPopMatrix();

    // أضواء ضباب صغيرة
    glColor3f(1.0f, 1.0f, 0.85f);
    glPushMatrix();
    glTranslatef(0.75f, 0.38f, 1.88f);
    gluSphere(quad, 0.07f, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.75f, 0.38f, 1.88f);
    gluSphere(quad, 0.07f, 15, 15);
    glPopMatrix();

    GLfloat no_emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);

    // ========== 10. الأضواء الخلفية ==========
    glBindTexture(GL_TEXTURE_2D, tex_taillight);
    glColor3f(0.95f, 0.12f, 0.12f);

    // أضواء خلفية رئيسية
    glPushMatrix();
    glTranslatef(0.7f, 0.6f, -1.88f);
    glScalef(0.16f, 0.13f, 0.09f);
    DrawCustomCube();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.7f, 0.6f, -1.88f);
    glScalef(0.16f, 0.13f, 0.09f);
    DrawCustomCube();
    glPopMatrix();

    // أضواء فرامل
    glColor3f(1.0f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(0.8f, 0.75f, -1.87f);
    glScalef(0.09f, 0.09f, 0.06f);
    DrawCustomCube();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.8f, 0.75f, -1.87f);
    glScalef(0.09f, 0.09f, 0.06f);
    DrawCustomCube();
    glPopMatrix();

    // أضواء رجوع بيضاء
    glColor3f(0.98f, 0.98f, 0.98f);
    glPushMatrix();
    glTranslatef(0.6f, 0.45f, -1.87f);
    glScalef(0.09f, 0.09f, 0.06f);
    DrawCustomCube();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.6f, 0.45f, -1.87f);
    glScalef(0.09f, 0.09f, 0.06f);
    DrawCustomCube();
    glPopMatrix();

    // ========== 11. المرايا الجانبية ==========
    glBindTexture(GL_TEXTURE_2D, tex_car_body);
    glColor3f(r, g, b);

    // مرآة يمين
    glPushMatrix();
    glTranslatef(1.1f, 1.2f, 0.9f);
    glRotatef(18, 0, 0, 1);
    glScalef(0.06f, 0.06f, 0.14f);
    DrawCustomCube();
    glTranslatef(1.5f, 0, 0);
    glBindTexture(GL_TEXTURE_2D, tex_glass);
    glColor3f(0.6f, 0.7f, 0.8f);
    glScalef(1.4f, 2.5f, 1.3f);
    DrawCustomCube();
    glPopMatrix();

    // مرآة يسار
    glBindTexture(GL_TEXTURE_2D, tex_car_body);
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(-1.1f, 1.2f, 0.9f);
    glRotatef(-18, 0, 0, 1);
    glScalef(0.06f, 0.06f, 0.14f);
    DrawCustomCube();
    glTranslatef(-1.5f, 0, 0);
    glBindTexture(GL_TEXTURE_2D, tex_glass);
    glColor3f(0.6f, 0.7f, 0.8f);
    glScalef(1.4f, 2.5f, 1.3f);
    DrawCustomCube();
    glPopMatrix();

    // ========== 12. المصدات ==========
    glBindTexture(GL_TEXTURE_2D, tex_metal);
    glColor3f(0.25f, 0.25f, 0.28f);

    // مصد أمامي
    glPushMatrix();
    glTranslatef(0, 0.25f, 2.0f);
    glScalef(1.9f, 0.14f, 0.14f);
    DrawCustomCube();
    glPopMatrix();

    // حامي المصد السفلي
    glColor3f(0.15f, 0.15f, 0.15f);
    glPushMatrix();
    glTranslatef(0, 0.15f, 2.02f);
    glScalef(1.7f, 0.06f, 0.1f);
    DrawCustomCube();
    glPopMatrix();

    // مصد خلفي
    glColor3f(0.25f, 0.25f, 0.28f);
    glPushMatrix();
    glTranslatef(0, 0.3f, -1.96f);
    glScalef(1.9f, 0.16f, 0.12f);
    DrawCustomCube();
    glPopMatrix();

    // ========== 13. شبكة التهوية ==========
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.1f, 0.1f, 0.1f);

    glPushMatrix();
    glTranslatef(0, 0.52f, 1.96f);
    glScalef(0.8f, 0.22f, 0.03f);
    DrawCustomCube();
    glPopMatrix();

    // خطوط الشبكة
    glLineWidth(1.8f);
    glBegin(GL_LINES);
    for (int i = 0; i < 7; i++) {
        float y = 0.42f + (i * 0.033f);
        glVertex3f(-0.4f, y, 1.97f);
        glVertex3f(0.4f, y, 1.97f);
    }
    glEnd();

    // شعار في المنتصف
    glEnable(GL_TEXTURE_2D);
    glColor3f(0.7f, 0.7f, 0.75f);
    glPushMatrix();
    glTranslatef(0, 0.68f, 1.98f);
    gluSphere(quad, 0.09f, 15, 15);
    glPopMatrix();

    // ========== 14. المقاعد الداخلية ==========
    glBindTexture(GL_TEXTURE_2D, tex_interior);
    glColor3f(0.15f, 0.15f, 0.15f);

    // المقاعد الأمامية (يمين ويسار)
    for (int i = 0; i < 2; i++) {
        float xPos = i == 0 ? 0.5f : -0.5f;

        glPushMatrix();
        glTranslatef(xPos, 0.42f, 0.5f);

        // قاعدة المقعد
        glPushMatrix();
        glScalef(0.38f, 0.14f, 0.5f);
        DrawCustomCube();
        glPopMatrix();

        // ظهر المقعد
        glPushMatrix();
        glTranslatef(0, 0.42f, -0.2f);
        glRotatef(-12, 1, 0, 0);
        glScalef(0.38f, 0.55f, 0.14f);
        DrawCustomCube();
        glPopMatrix();

        // مسند الرأس
        glPushMatrix();
        glTranslatef(0, 0.78f, -0.22f);
        glScalef(0.28f, 0.18f, 0.12f);
        DrawCustomCube();
        glPopMatrix();

        glPopMatrix();
    }

    // المقعد الخلفي
    glPushMatrix();
    glTranslatef(0, 0.42f, -0.8f);

    // قاعدة
    glPushMatrix();
    glScalef(1.5f, 0.14f, 0.5f);
    DrawCustomCube();
    glPopMatrix();

    // ظهر
    glPushMatrix();
    glTranslatef(0, 0.42f, -0.2f);
    glRotatef(-15, 1, 0, 0);
    glScalef(1.5f, 0.55f, 0.14f);
    DrawCustomCube();
    glPopMatrix();

    glPopMatrix();

    // ========== 15. لوحة القيادة ==========
    glBindTexture(GL_TEXTURE_2D, tex_dashboard);
    glColor3f(0.08f, 0.08f, 0.08f);

    glPushMatrix();
    glTranslatef(0, 0.75f, 1.5f);
    glRotatef(-28, 1, 0, 0);
    glScalef(1.65f, 0.4f, 0.14f);
    DrawCustomCube();
    glPopMatrix();

    // شاشة العداد
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.05f, 0.18f, 0.25f);
    glPushMatrix();
    glTranslatef(0, 0.84f, 1.42f);
    glRotatef(-28, 1, 0, 0);
    glScalef(0.45f, 0.18f, 0.03f);
    DrawCustomCube();
    glPopMatrix();

    // شاشة وسط (ترفيهية)
    glColor3f(0.02f, 0.02f, 0.02f);
    glPushMatrix();
    glTranslatef(0, 0.92f, 1.25f);
    glScalef(0.35f, 0.28f, 0.06f);
    DrawCustomCube();
    glPopMatrix();

    // أزرار التحكم
    glColor3f(0.35f, 0.35f, 0.35f);
    for (int i = 0; i < 6; i++) {
        glPushMatrix();
        glTranslatef(-0.25f + (i * 0.1f), 0.63f, 1.52f);
        gluSphere(quad, 0.022f, 10, 10);
        glPopMatrix();
    }

    // ========== 16. عجلة القيادة (المقود) ==========
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_steering);
    glColor3f(0.12f, 0.12f, 0.12f);

    glPushMatrix();
    glTranslatef(-0.38f, 0.88f, 1.3f);
    glRotatef(90, 0, 1, 0);
    glRotatef(-22, 0, 0, 1);

    // الإطار الخارجي
    // بدلاً من glutSolidTorus(0.045f, 0.2f, 18, 28);
    DrawCustomTorus(0.045f, 0.2f, 18, 28);

    // الأذرع الثلاثة
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.18f, 0.18f, 0.18f);

    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glRotatef(i * 120.0f, 0, 0, 1);
        glBegin(GL_QUADS);
        glVertex3f(0.0f, -0.025f, 0.0f);
        glVertex3f(0.2f, -0.025f, 0.0f);
        glVertex3f(0.2f, 0.025f, 0.0f);
        glVertex3f(0.0f, 0.025f, 0.0f);
        glEnd();
        glPopMatrix();
    }

    // المركز (شعار)
    glColor3f(0.35f, 0.35f, 0.35f);
    gluDisk(quad, 0.0f, 0.07f, 20, 1);

    glPopMatrix();

    // ========== 17. ماسورة العادم ==========
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_metal);
    glColor3f(0.38f, 0.38f, 0.42f);

    // ماسورة يمين
    glPushMatrix();
    glTranslatef(0.55f, 0.18f, -1.92f);
    glRotatef(90, 0, 1, 0);
    gluCylinder(quad, 0.05f, 0.05f, 0.18f, 16, 2);
    glPopMatrix();

    // ماسورة يسار
    glPushMatrix();
    glTranslatef(-0.55f, 0.18f, -1.92f);
    glRotatef(90, 0, 1, 0);
    gluCylinder(quad, 0.05f, 0.05f, 0.18f, 16, 2);
    glPopMatrix();

    // الجزء الداخلي الأسود
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.05f, 0.05f, 0.05f);

    glPushMatrix();
    glTranslatef(0.55f, 0.18f, -1.95f);
    glRotatef(90, 0, 1, 0);
    gluDisk(quad, 0.0f, 0.045f, 16, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.55f, 0.18f, -1.95f);
    glRotatef(90, 0, 1, 0);
    gluDisk(quad, 0.0f, 0.045f, 16, 1);
    glPopMatrix();

    // ========== 18. هوائيات الراديو ==========
    glColor3f(0.15f, 0.15f, 0.15f);
    glPushMatrix();
    glTranslatef(0.85f, 1.65f, -0.8f);
    glRotatef(-15, 1, 0, 0);
    gluCylinder(quad, 0.012f, 0.008f, 0.25f, 8, 2);
    glPopMatrix();

    // ========== 19. مساحات الزجاج الأمامي ==========
    glColor3f(0.1f, 0.1f, 0.1f);

    // مساحة يمين
    glPushMatrix();
    glTranslatef(0.3f, 0.77f, 1.73f);
    glRotatef(-25, 0, 0, 1);
    glScalef(0.015f, 0.5f, 0.02f);
    DrawCustomCube();
    glPopMatrix();

    // مساحة يسار
    glPushMatrix();
    glTranslatef(-0.3f, 0.77f, 1.73f);
    glRotatef(25, 0, 0, 1);
    glScalef(0.015f, 0.5f, 0.02f);
    DrawCustomCube();
    glPopMatrix();

    // ========== 20. تفاصيل إضافية - خطوط الجسم ==========
    glDisable(GL_LIGHTING);
    glColor3f(0.05f, 0.05f, 0.05f);
    glLineWidth(2.5f);

    // خط جانبي رياضي - يمين
    glBegin(GL_LINES);
    glVertex3f(0.92f, 0.6f, 1.5f);
    glVertex3f(0.92f, 0.55f, -1.4f);
    glEnd();

    // خط جانبي رياضي - يسار
    glBegin(GL_LINES);
    glVertex3f(-0.92f, 0.6f, 1.5f);
    glVertex3f(-0.92f, 0.55f, -1.4f);
    glEnd();

    glEnable(GL_LIGHTING);

    // ========== 21. فتحات التهوية الجانبية ==========
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.08f, 0.08f, 0.08f);

    // فتحة يمين
    glPushMatrix();
    glTranslatef(0.91f, 0.5f, 0.0f);
    glScalef(0.02f, 0.08f, 0.25f);
    DrawCustomCube();
    glPopMatrix();

    // فتحة يسار
    glPushMatrix();
    glTranslatef(-0.91f, 0.5f, 0.0f);
    glScalef(0.02f, 0.08f, 0.25f);
    DrawCustomCube();
    glPopMatrix();

    // ========== 22. لوحة الأرقام الأمامية ==========
    glColor3f(0.95f, 0.95f, 0.85f);
    glPushMatrix();
    glTranslatef(0, 0.32f, 1.98f);
    glScalef(0.5f, 0.12f, 0.02f);
    DrawCustomCube();
    glPopMatrix();

    // لوحة الأرقام الخلفية
    glPushMatrix();
    glTranslatef(0, 0.35f, -1.98f);
    glScalef(0.5f, 0.12f, 0.02f);
    DrawCustomCube();
    glPopMatrix();

    // ========== 23. الفرامل (تفاصيل خلف العجلات) ==========
    glColor3f(0.65f, 0.15f, 0.15f);

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelPositions[i][0], wheelPositions[i][1], wheelPositions[i][2]);

        float discOffset = (wheelPositions[i][0] > 0) ? 0.12f : -0.12f;
        glTranslatef(discOffset, 0, 0);
        glRotatef(90, 0, 1, 0);
        gluDisk(quad, 0.08f, 0.22f, 20, 1);

        glPopMatrix();
    }

    // ========== 24. تفصيل نهائي - خط الكروم العلوي ==========
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_metal);
    glColor3f(0.75f, 0.75f, 0.8f);

    // شريط كروم حول النوافذ - يمين
    glPushMatrix();
    glTranslatef(0.82f, 1.52f, 0.1f);
    glScalef(0.015f, 0.04f, 2.0f);
    DrawCustomCube();
    glPopMatrix();

    // شريط كروم حول النوافذ - يسار
    glPushMatrix();
    glTranslatef(-0.82f, 1.52f, 0.1f);
    glScalef(0.015f, 0.04f, 2.0f);
    DrawCustomCube();
    glPopMatrix();

    // ========== تنظيف ==========
    gluDeleteQuadric(quad);

    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPopMatrix();
}

void DrawModernFence(float length) {
    float newHeight = 6.0f;

    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glScalef(length, 0.4f, 0.4f);
    glBegin(GL_QUADS);
    glVertex3f(-0.5f, 0.0f, 0.5f); glVertex3f(0.5f, 0.0f, 0.5f);
    glVertex3f(0.5f, 1.0f, 0.5f);  glVertex3f(-0.5f, 1.0f, 0.5f);
    glEnd();
    glPopMatrix();

    for (float x = -length / 2; x <= length / 2; x += 4.0f) {
        glColor3f(0.0f, 0.0f, 0.0f);
        glPushMatrix();
        glTranslatef(x, 0.0f, 0.0f);
        glBegin(GL_QUADS);
        glVertex3f(-0.2f, 0.0f, 0.0f);
        glVertex3f(0.2f, 0.0f, 0.0f);
        glVertex3f(0.2f, newHeight, 0.0f);
        glVertex3f(-0.2f, newHeight, 0.0f);
        glEnd();
        glPopMatrix();

        glColor3f(0.4f, 0.4f, 0.4f);
        glBegin(GL_LINES);
        glVertex3f(x, newHeight * 0.3f, 0.0f); glVertex3f(x + 4.0f, newHeight * 0.3f, 0.0f);
        glVertex3f(x, newHeight * 0.7f, 0.0f); glVertex3f(x + 4.0f, newHeight * 0.7f, 0.0f);
        glEnd();
    }
}

void DrawLamp(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);

    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
    glVertex3f(-0.2f, 0.0f, 0.2f); glVertex3f(0.2f, 0.0f, 0.2f);
    glVertex3f(0.2f, 12.0f, 0.2f); glVertex3f(-0.2f, 12.0f, 0.2f);

    glVertex3f(-0.2f, 0.0f, -0.2f); glVertex3f(0.2f, 0.0f, -0.2f);
    glVertex3f(0.2f, 12.0f, -0.2f); glVertex3f(-0.2f, 12.0f, -0.2f);

    glVertex3f(0.2f, 0.0f, -0.2f); glVertex3f(0.2f, 0.0f, 0.2f);
    glVertex3f(0.2f, 12.0f, 0.2f); glVertex3f(0.2f, 12.0f, -0.2f);

    glVertex3f(-0.2f, 0.0f, -0.2f); glVertex3f(-0.2f, 0.0f, 0.2f);
    glVertex3f(-0.2f, 12.0f, 0.2f); glVertex3f(-0.2f, 12.0f, -0.2f);
    glEnd();

    glTranslatef(0.0f, 12.0f, 0.0f);

    if (isNight) {
        glDisable(GL_LIGHTING);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);

        glColor4f(1.0f, 0.9f, 0.0f, 5.0f);
        glPushMatrix();
        glScalef(2.5f, 2.5f, 2.5f);
        DrawCustomCube();
        glPopMatrix();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        glColor3f(1.0f, 1.0f, 0.4f);
    }
    else {
        glColor3f(0.8f, 0.8f, 0.0f);
    }
    glBegin(GL_QUADS);
    glVertex3f(-0.6f, 0.0f, 0.6f);  glVertex3f(0.6f, 0.0f, 0.6f);
    glVertex3f(0.6f, 1.0f, 0.6f);   glVertex3f(-0.6f, 1.0f, 0.6f);

    glVertex3f(-0.6f, 0.0f, -0.6f); glVertex3f(0.6f, 0.0f, -0.6f);
    glVertex3f(0.6f, 1.0f, -0.6f);  glVertex3f(-0.6f, 1.0f, -0.6f);

    glVertex3f(0.6f, 0.0f, -0.6f);  glVertex3f(0.6f, 0.0f, 0.6f);
    glVertex3f(0.6f, 1.0f, 0.6f);   glVertex3f(0.6f, 1.0f, -0.6f);

    glVertex3f(-0.6f, 0.0f, -0.6f); glVertex3f(-0.6f, 0.0f, 0.6f);
    glVertex3f(-0.6f, 1.0f, 0.6f);  glVertex3f(-0.6f, 1.0f, -0.6f);

    glVertex3f(-0.6f, 1.0f, -0.6f); glVertex3f(0.6f, 1.0f, -0.6f);
    glVertex3f(0.6f, 1.0f, 0.6f);  glVertex3f(-0.6f, 1.0f, 0.6f);
    glEnd();

    if (isNight) glEnable(GL_LIGHTING);
    glPopMatrix();
}

void drawString(const char* str) {
    static int base = 0;
    static bool fontBuilt = false;
    if (!fontBuilt) {
        base = glGenLists(96);
        wglUseFontBitmaps(wglGetCurrentDC(), 32, 96, base);
        fontBuilt = true;
    }
    glListBase(base - 32);
    glCallLists(strlen(str), GL_UNSIGNED_BYTE, str);
}

void DrawCustomCylinder(float radius, float height) {
    int sections = 20;
    float angle;

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= sections; i++) {
        angle = i * 2.0f * 3.14159f / sections;
        float x = radius * cos(angle);
        float y = radius * sin(angle);

        glVertex3f(x, y, 0.0f);
        glVertex3f(x, y, height);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= sections; i++) {
        angle = i * 2.0f * 3.14159f / sections;
        glVertex3f(radius * cos(angle), radius * sin(angle), 0.0f);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, height);
    for (int i = 0; i <= sections; i++) {
        angle = i * 2.0f * 3.14159f / sections;
        glVertex3f(radius * cos(angle), radius * sin(angle), height);
    }
    glEnd();
}



void DrawDetailedCar(float r, float g, float b) {
    glPushMatrix();
    glScalef(1.5f, 1.5f, 1.5f);

    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(0.0f, 0.4f, 0.0f);
    glScalef(6.5f, 0.8f, 3.2f);
    DrawCustomCube();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.6f, 1.3f, 0.0f);
    glScalef(2.8f, 1.0f, 3.0f);
    DrawCustomCube();
    glPopMatrix();

    glColor3f(0.1f, 0.2f, 0.3f);
    glPushMatrix();
    glTranslatef(-0.82f, 1.3f, 0.0f);

    glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

    glScalef(0.1f, 0.72f, 2.9f);
    DrawCustomCube();
    glPopMatrix();

    glColor3f(0.1f, 0.1f, 0.1f);
    for (float zOffset : {1.51f, -1.51f}) {
        glPushMatrix();
        glTranslatef(0.6f, 1.3f, zOffset);
        glScalef(2.2f, 0.7f, 0.1f);
        DrawCustomCube();
        glPopMatrix();
    }

    glColor3f(1.0f, 1.0f, 1.0f);
    for (float zOffset : {1.0f, -1.0f}) {
        glPushMatrix();
        glTranslatef(-3.26f, 0.5f, zOffset);
        glScalef(0.1f, 0.3f, 0.6f);
        DrawCustomCube();
        glPopMatrix();
    }
    glColor3f(0.8f, 0.0f, 0.0f);
    for (float zOffset : {1.2f, -1.2f}) {
        glPushMatrix();
        glTranslatef(3.26f, 0.5f, zOffset);
        glScalef(0.1f, 0.2f, 0.5f);
        DrawCustomCube();
        glPopMatrix();
    }

    float wheelX[] = { -2.1f, -2.1f, 2.2f, 2.2f };
    float wheelZ[] = { 1.35f, -1.85f, 1.35f, -1.85f };

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelX[i], 0.15f, wheelZ[i]);

        glColor3f(0.05f, 0.05f, 0.05f);
        DrawCustomCylinder(0.65f, 0.5f);

        glColor3f(0.8f, 0.8f, 0.8f);
        float rimOffset = (wheelZ[i] > 0) ? 0.35f : -0.1f;
        glTranslatef(0.0f, 0.0f, rimOffset);
        DrawCustomCylinder(0.45f, 0.2f);
        glPopMatrix();
    }

    glPopMatrix();
}

void DrawSportCar(float r, float g, float b) {
    glPushMatrix();
    glScalef(1.5f, 1.5f, 1.5f);

    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(0.0f, 0.4f, 0.0f);
    glScalef(6.5f, 0.8f, 3.2f);
    DrawCustomCube();
    glPopMatrix();

    glColor3f(0.1f, 0.2f, 0.3f);
    glPushMatrix();
    glTranslatef(-0.82f, 1.2f, 0.0f);

    glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

    glScalef(0.1f, 0.72f, 2.9f);
    DrawCustomCube();
    glPopMatrix();

    glColor3f(0.1f, 0.1f, 0.1f);
    for (float zOffset : {1.51f, -1.51f}) {
        glPushMatrix();
        glTranslatef(0.6f, 0.9f, zOffset);
        glScalef(2.2f, 0.7f, 0.1f);
        DrawCustomCube();
        glPopMatrix();
    }

    glColor3f(1.0f, 1.0f, 1.0f);
    for (float zOffset : {1.0f, -1.0f}) {
        glPushMatrix();
        glTranslatef(-3.26f, 0.5f, zOffset);
        glScalef(0.1f, 0.3f, 0.6f);
        DrawCustomCube();
        glPopMatrix();
    }
    glColor3f(0.8f, 0.0f, 0.0f);
    for (float zOffset : {1.2f, -1.2f}) {
        glPushMatrix();
        glTranslatef(3.26f, 0.5f, zOffset);
        glScalef(0.1f, 0.2f, 0.5f);
        DrawCustomCube();
        glPopMatrix();
    }

    float wheelX[] = { -2.1f, -2.1f, 2.2f, 2.2f };
    float wheelZ[] = { 1.35f, -1.85f, 1.35f, -1.85f };

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelX[i], 0.14f, wheelZ[i]);

        glColor3f(0.05f, 0.05f, 0.05f);
        DrawCustomCylinder(0.65f, 0.5f);

        glColor3f(0.8f, 0.8f, 0.8f);
        float rimOffset = (wheelZ[i] > 0) ? 0.35f : -0.1f;
        glTranslatef(0.0f, 0.0f, rimOffset);
        DrawCustomCylinder(0.45f, 0.2f);
        glPopMatrix();
    }

    glPopMatrix();
}

void DrawTruck(float r, float g, float b) {
    glPushMatrix();
    glScalef(2.4f, 2.4f, 2.4f);

    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    glScalef(7.0f, 1.2f, 3.5f);
    DrawCustomCube();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-2.25f, 1.8f, 0.0f);
    glScalef(2.5f, 1.8f, 3.4f);
    DrawCustomCube();
    glPopMatrix();

    glColor3f(0.1f, 0.2f, 0.3f);
    glPushMatrix();
    glTranslatef(-3.6f, 1.9f, 0.0f);

    glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

    glScalef(0.1f, 1.0f, 2.9f);
    DrawCustomCube();
    glPopMatrix();

    glColor3f(1.0f, 1.0f, 1.0f);
    for (float zOffset : {1.0f, -1.0f}) {
        glPushMatrix();
        glTranslatef(-3.57f, 0.5f, zOffset);
        glScalef(0.1f, 0.3f, 0.6f);
        DrawCustomCube();
        glPopMatrix();
    }
    glColor3f(0.8f, 0.0f, 0.0f);
    for (float zOffset : {1.2f, -1.2f}) {
        glPushMatrix();
        glTranslatef(3.57f, 0.5f, zOffset);
        glScalef(0.1f, 0.2f, 0.5f);
        DrawCustomCube();
        glPopMatrix();
    }

    float wheelX[] = { -2.1f, -2.1f, 2.2f, 2.2f };
    float wheelZ[] = { 1.35f, -1.85f, 1.35f, -1.85f };

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelX[i], 0.25f, wheelZ[i]);

        glColor3f(0.05f, 0.05f, 0.05f);
        DrawCustomCylinder(0.65f, 0.5f);

        glColor3f(0.8f, 0.8f, 0.8f);
        float rimOffset = (wheelZ[i] > 0) ? 0.35f : -0.1f;
        glTranslatef(0.0f, 0.0f, rimOffset);
        DrawCustomCylinder(0.45f, 0.2f);
        glPopMatrix();
    }

    glPopMatrix();
}



void DrawCurvedTrack(float centerX, float centerZ, float radius, float startAngle, float endAngle, float width) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_asphalt);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUAD_STRIP);
    int segments = 20;
    for (int i = 0; i <= segments; i++) {
        float angle = startAngle + (endAngle - startAngle) * (float)i / segments;
        float rad = angle * 3.14159f / 180.0f;

        float xOut = centerX + (radius + width / 2) * cos(rad);
        float zOut = centerZ + (radius + width / 2) * sin(rad);
        float xIn = centerX + (radius - width / 2) * cos(rad);
        float zIn = centerZ + (radius - width / 2) * sin(rad);

        glTexCoord2f((float)i * 0.5f, 0.0f); glVertex3f(xIn, 0.06f, zIn);
        glTexCoord2f((float)i * 0.5f, 1.0f); glVertex3f(xOut, 0.06f, zOut);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

void DrawStraightTrack(float x1, float z1, float x2, float z2, float width) {
    float dx = x2 - x1;
    float dz = z2 - z1;
    float len = sqrt(dx * dx + dz * dz);
    float ux = -dz / len * (width / 2);
    float uz = dx / len * (width / 2);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_asphalt);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f);   glVertex3f(x1 + ux, 0.06f, z1 + uz);
    glTexCoord2f(len / 10, 0.0f); glVertex3f(x2 + ux, 0.06f, z2 + uz);
    glTexCoord2f(len / 10, 1.0f); glVertex3f(x2 - ux, 0.06f, z2 - uz);
    glTexCoord2f(0.0f, 1.0f);   glVertex3f(x1 - ux, 0.06f, z1 - uz);
    glEnd();
}


void DrawBuilding(float x, float z, float width, float height, float depth, GLuint texture) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    // الوجه الأمامي
    glTexCoord2f(0, 0); glVertex3f(x - width / 2, 0, z + depth / 2);
    glTexCoord2f(2, 0); glVertex3f(x + width / 2, 0, z + depth / 2);
    glTexCoord2f(2, 2); glVertex3f(x + width / 2, height, z + depth / 2);
    glTexCoord2f(0, 2); glVertex3f(x - width / 2, height, z + depth / 2);

    // الوجه الخلفي
    glTexCoord2f(0, 0); glVertex3f(x - width / 2, 0, z - depth / 2);
    glTexCoord2f(2, 0); glVertex3f(x + width / 2, 0, z - depth / 2);
    glTexCoord2f(2, 2); glVertex3f(x + width / 2, height, z - depth / 2);
    glTexCoord2f(0, 2); glVertex3f(x - width / 2, height, z - depth / 2);

    // الوجه الأيمن
    glTexCoord2f(0, 0); glVertex3f(x + width / 2, 0, z - depth / 2);
    glTexCoord2f(2, 0); glVertex3f(x + width / 2, 0, z + depth / 2);
    glTexCoord2f(2, 2); glVertex3f(x + width / 2, height, z + depth / 2);
    glTexCoord2f(0, 2); glVertex3f(x + width / 2, height, z - depth / 2);

    // الوجه الأيسر
    glTexCoord2f(0, 0); glVertex3f(x - width / 2, 0, z - depth / 2);
    glTexCoord2f(2, 0); glVertex3f(x - width / 2, 0, z + depth / 2);
    glTexCoord2f(2, 2); glVertex3f(x - width / 2, height, z + depth / 2);
    glTexCoord2f(0, 2); glVertex3f(x - width / 2, height, z - depth / 2);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

bool IsCollision(float x, float z) {
    // 1. السور الخارجي (الحدود القصوى للمدينة)
    if (x > 180.0f || x < -180.0f || z > 180.0f || z < -180.0f) return true;

    // 2. الحائط الخلفي (الذي يقع خلف اللوحة الإعلانية عند Z = -60)
    // نضع منطقة تصادم تبدأ من Z = -55 فما دون لمنع الاقتراب من الحائط
    if (z < -55.0f) return true;

    // 3. تصادم الغرف الأربع (مساحة كل غرفة مع أمان)
    float roomX[4] = { 29.0f, 29.0f, -29.0f, -29.0f };
    float roomZ[4] = { -37.0f, 22.0f, -37.0f, 22.0f };
    float margin = 17.0f; // مسافة الأمان حول مركز كل غرفة

    for (int i = 0; i < 4; i++) {
        if (x > (roomX[i] - margin) && x < (roomX[i] + margin) &&
            z >(roomZ[i] - margin) && z < (roomZ[i] + margin)) {
            return true;
        }
    }

    return false; // لا يوجد تصادم
}



void DrawShowroom() {

    //Billboard
    glPushMatrix();

    if (isNight) {
        glDisable(GL_LIGHTING);
        glColor3f(0.8f, 1.0f, 0.8f);
    }
    else {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_sign);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, 0.0f, -60.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, 0.0f, -60.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 48.0f, -60.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 48.0f, -60.0f);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    if (isNight) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);
        glColor4f(0.0f, 1.0f, 0.4f, 0.3f);
        float cornersX[] = { -50.0f, 50.0f, 50.0f, -50.0f };
        float cornersY[] = { 0.0f, 0.0f, 48.0f, 48.0f };
        for (int j = 0; j < 4; j++) {
            glPushMatrix();
            glTranslatef(cornersX[j], cornersY[j], -59.9f);
            glBegin(GL_QUADS);
            glVertex3f(-5.0f, -5.0f, 0.0f);
            glVertex3f(5.0f, -5.0f, 0.0f);
            glVertex3f(5.0f, 5.0f, 0.0f);
            glVertex3f(-5.0f, 5.0f, 0.0f);
            glEnd();
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    }
    glPopMatrix();
    /////////////////////////////////////////////////////////////////////
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_grass);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f);   glVertex3f(-200.0f, -0.1f, -200.0f);
    glTexCoord2f(20.0f, 0.0f);  glVertex3f(200.0f, -0.1f, -200.0f);
    glTexCoord2f(20.0f, 20.0f); glVertex3f(200.0f, -0.1f, 200.0f);
    glTexCoord2f(0.0f, 20.0f);  glVertex3f(-200.0f, -0.1f, 200.0f);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    DrawLamp(45.0f, 58.0f);
    DrawLamp(-45.0f, 58.0f);
    DrawLamp(45.0f, -55.0f);
    DrawLamp(-45.0f, -55.0f);
    DrawLamp(110, 100);
    DrawLamp(110, 70);
    DrawLamp(110, 40);
    DrawLamp(110, 10);
    DrawLamp(110, -20);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_asphalt);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f);   glVertex3f(-50.0f, 0.05f, -60.0f);
    glTexCoord2f(10.0f, 0.0f);  glVertex3f(50.0f, 0.05f, -60.0f);
    glTexCoord2f(10.0f, 12.0f); glVertex3f(50.0f, 0.05f, 60.0f);
    glTexCoord2f(0.0f, 12.0f);  glVertex3f(-50.0f, 0.05f, 60.0f);
    glEnd();
    glDisable(GL_TEXTURE_2D);



    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        float xPos = (i < 2) ? 29.0f : -29.0f;
        float zPos = (i % 2 == 0) ? -37.0f : 22.0f;
        glTranslatef(xPos, 0.0f, zPos);

        // أرضية الغرفة 
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex_floor[i]);
        if (isNight) glColor3f(0.6f, 0.6f, 0.6f); // تقتيم الأرضية في الليل
        else glColor3f(1.0f, 1.0f, 1.0f);

        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-15.0f, 0.1f, -15.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(15.0f, 0.1f, -15.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(15.0f, 0.1f, 15.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-15.0f, 0.1f, 15.0f);
        glEnd();

        // سقف الغرفة 
        glBindTexture(GL_TEXTURE_2D, tex_ceiling);
        if (isNight) {
            glDisable(GL_LIGHTING); 
            glColor3f(1.0f, 1.0f, 0.8f); 
        }
        else {
            glColor3f(1.0f, 1.0f, 1.0f);
        }
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-15.0f, 12.0f, -15.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(15.0f, 12.0f, -15.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(15.0f, 12.0f, 15.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-15.0f, 12.0f, 15.0f);
        glEnd();
        if (isNight) glEnable(GL_LIGHTING);

        //  تأثير التوهج الداخلي
        if (isNight) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glDisable(GL_LIGHTING);
            glDepthMask(GL_FALSE);
            glColor4f(1.0f, 0.9f, 0.2f, 0.15f);
            glPushMatrix();
            glTranslatef(0.0f, 6.0f, 0.0f);
            glScalef(29.0f, 11.5f, 29.0f);
            DrawCustomCube();
            glPopMatrix();
            glDepthMask(GL_TRUE);
            glDisable(GL_BLEND);
            glEnable(GL_LIGHTING);
        }

        // جدران الغرفة
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex_wall);
        if (isNight) glColor3f(0.5f, 0.5f, 0.5f); 
        else glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);
        // الجدران (الخلفي والجانبيان)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-15.0f, 0.0f, -15.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(15.0f, 0.0f, -15.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(15.0f, 12.0f, -15.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-15.0f, 12.0f, -15.0f);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(-15.0f, 0.0f, -15.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-15.0f, 0.0f, 15.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-15.0f, 12.0f, 15.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-15.0f, 12.0f, -15.0f);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(15.0f, 0.0f, -15.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(15.0f, 0.0f, 15.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(15.0f, 12.0f, 15.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(15.0f, 12.0f, -15.0f);
        glEnd();
        glDisable(GL_TEXTURE_2D);

        // --- 5. العارضة العلوية ---
        glColor3f(0.2f, 0.2f, 0.2f);
        glBegin(GL_QUADS);
        glVertex3f(-15.0f, 11.0f, 15.0f); glVertex3f(15.0f, 11.0f, 15.0f);
        glVertex3f(15.0f, 12.0f, 15.0f);  glVertex3f(-15.0f, 12.0f, 15.0f);
        glEnd();

        //   حركة الأبواب الزجاجية 
        if (isDoorOpen[i]) {
            if (doorAngles[i] < 85.0f) doorAngles[i] += 0.4f;
        }
        else {
            if (doorAngles[i] > 0.0f) doorAngles[i] -= 0.4f;
        }

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glColor4f(0.3f, 0.6f, 0.9f, 0.4f); 

        // الباب الأيمن
        glPushMatrix();
        glTranslatef(15.0f, 0.0f, 15.1f);
        glRotatef(-doorAngles[i], 0.0f, 1.0f, 0.0f);
        glBegin(GL_QUADS);
        glVertex3f(-15.0f, 0.1f, 0.0f); glVertex3f(0.0f, 0.1f, 0.0f);
        glVertex3f(0.0f, 11.0f, 0.0f); glVertex3f(-15.0f, 11.0f, 0.0f);
        glEnd();
        glPopMatrix();

        // الباب الأيسر
        glPushMatrix();
        glTranslatef(-15.0f, 0.0f, 15.1f);
        glRotatef(doorAngles[i], 0.0f, 1.0f, 0.0f);
        glBegin(GL_QUADS);
        glVertex3f(0.0f, 0.1f, 0.0f); glVertex3f(15.0f, 0.1f, 0.0f);
        glVertex3f(15.0f, 11.0f, 0.0f); glVertex3f(0.0f, 11.0f, 0.0f);
        glEnd();
        glPopMatrix();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        // الآرمة المضيئة 
        const char* labels[] = { "Sport Cars", "Family Cars", "Luxury Sedan", "Truks" };
        glPushMatrix();
        glTranslatef(0.0f, 11.0f, 15.0f);
        if (isNight) {
            glDisable(GL_LIGHTING);
            glColor3f(1.0f, 1.0f, 1.0f); // خلفية بيضاء مشعة
        }
        else {
            glColor3f(0.1f, 0.1f, 0.1f); // خلفية سوداء نهاراً
        }

        glBegin(GL_QUADS);
        glVertex3f(-10.0f, 0.0f, 0.0f); glVertex3f(10.0f, 0.0f, 0.0f);
        glVertex3f(10.0f, 4.0f, 0.0f); glVertex3f(-10.0f, 4.0f, 0.0f);
        glEnd();

        if (isNight) glColor3f(0.0f, 0.0f, 0.0f); 
        else glColor3f(1.0f, 1.0f, 1.0f);   

        glRasterPos3f(-7.0f, 1.5f, 0.1f);
        drawString(labels[i]);
        if (isNight) glEnable(GL_LIGHTING);
        glPopMatrix();

        glPopMatrix();
    }

    glPushMatrix(); glTranslatef(50.0f, 0.0f, 0.0f); glRotatef(90.0f, 0.0f, 1.0f, 0.0f); DrawModernFence(120.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-50.0f, 0.0f, 0.0f); glRotatef(90.0f, 0.0f, 1.0f, 0.0f); DrawModernFence(120.0f); glPopMatrix();

    glPushMatrix();
    glTranslatef(doorOffset, 0.0f, 60.0f);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS); glVertex3f(-10.0f, 0.0f, 0.0f); glVertex3f(10.0f, 0.0f, 0.0f); glVertex3f(10.0f, 6.0f, 0.0f); glVertex3f(-10.0f, 6.0f, 0.0f); glEnd();
    glDisable(GL_BLEND);
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tex_door_logo); glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS); glTexCoord2f(0.0f, 0.0f); glVertex3f(-10.0f, 6.0f, 0.01f); glTexCoord2f(1.0f, 0.0f); glVertex3f(10.0f, 6.0f, 0.01f); glTexCoord2f(1.0f, 1.0f); glVertex3f(10.0f, 12.0f, 0.01f); glTexCoord2f(0.0f, 1.0f); glVertex3f(-10.0f, 12.0f, 0.01f); glEnd();
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();

    glPushMatrix(); glTranslatef(30.0f, 0.0f, 60.0f); DrawModernFence(41.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-29.4f, 0.0f, 60.0f); DrawModernFence(41.0f); glPopMatrix();

    //حلبة الدريفت
    glClear(GL_STENCIL_BUFFER_BIT); glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 1, 0xFF); glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);
    DrawStraightTrack(0, 40, 0, 100, 20);
    DrawCurvedTrack(40, 100, 40, 180, 0, 20);
    DrawStraightTrack(80, 100, 80, -20, 20);
    DrawCurvedTrack(110, -20, 30, 180, 360, 20);
    DrawStraightTrack(140, -20, 140, 100, 20);
    DrawCurvedTrack(110, 100, -30, 180, 360, 20);

    glStencilFunc(GL_NOTEQUAL, 1, 0xFF); glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tex_grass);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-200.0f, -0.1f, -200.0f);
    glTexCoord2f(20.0f, 0.0f); glVertex3f(200.0f, -0.1f, -200.0f);
    glTexCoord2f(20.0f, 20.0f); glVertex3f(200.0f, -0.1f, 200.0f);
    glTexCoord2f(0.0f, 20.0f); glVertex3f(-200.0f, -0.1f, 200.0f);
    glEnd();
    glDisable(GL_STENCIL_TEST);

    for (float i = -200; i <= 200; i += 40) DrawBuilding(i, -200, 38, 120.0f, 30, tex_building);
    for (float i = -200; i <= 200; i += 40) DrawBuilding(200, i, 30, 120.0f, 38, tex_building);
    for (float i = -200; i <= 200; i += 40) DrawBuilding(-200, i, 30, 120.0f, 38, tex_building);
    for (float i = -200; i <= 200; i += 40) DrawBuilding(i, 200, 38, 120.0f, 30, tex_building);

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(carX[i], 1.0f, carZ[i]);

        glRotatef(carAngle[i], 0.0f, 1.0f, 0.0f);

        if (i == 0) { // الشاحنة
            glTranslatef(5.0f, 0.0f, -0.5f);
            glScalef(1.0f, 1.0f, 1.0f);      
            DrawTruck(0.35f, 0.35f, 0.35f);
        }
        else if (i == 1) {
            glTranslatef(5.0f, -0.2f, 0.0f);
            glScalef(1.6f, 1.6f, 1.6f);
            DrawDetailedCar(0.1f, 0.2f, 0.8f);// blue
        }
        else if (i == 2) { // السيارة الرياضية
            glTranslatef(5.0f, -0.2f, 0.0f);
            glScalef(1.6f, 1.6f, 1.6f);
            DrawSportCar(0.9f, 0.0f, 0.0f); //white
        }
        else {
            glTranslatef(4.5f, -0.2f, 0.0f);
            glScalef(1.8f, 1.8f, 1.8f);
            DrawDetailedCar(0.75f, 0.60f, 0.18f);//gold
        }

        glPopMatrix();
    }

    glPushMatrix();

    glTranslatef(0.0f, 0.1f, 0.0f);

    glRotatef(0.0f, 0.0f, 1.0f, 0.0f);


    glScalef(4.0f, 4.0f, 4.0f);

  
    glPopMatrix();
}


//  Camera
void HandleInput() {
    if (isInsideCar) {
        //  قيادة السيارة 
        if (keys['W']) { if (carSpeed < 0.8f) carSpeed += 0.005f; }
        else if (keys['S']) { if (carSpeed > -0.4f) carSpeed -= 0.005f; }
        else { carSpeed *= 0.95f; } // تصادم

        if (abs(carSpeed) > 0.01f) {
            if (keys['D']) MainCarAngle += 1.2f;
            if (keys['A']) MainCarAngle -= 1.2f;
        }

        
        float nextCarX = carXX + cos(MainCarAngle * 0.01745f) * carSpeed;
        float nextCarZ = carZZ + sin(MainCarAngle * 0.01745f) * carSpeed;

        //تطبيق التصادم
        if (!IsCollision(nextCarX, carZZ)) carXX = nextCarX;
        if (!IsCollision(carXX, nextCarZ)) carZZ = nextCarZ;

        //  الكاميرا خلف السيارة
        float dist = 40.0f;
        camX = carXX - cos(MainCarAngle * 0.01745f) * dist;
        camZ = carZZ - sin(MainCarAngle * 0.01745f) * dist;
        camY = 14.0f;
        yaw = MainCarAngle; // الكاميرا للأمام 
    }
    else {
        //   المشي العادي    
        float walkSpeed = 0.4f;
        float dirX = cos(yaw * 0.01745f);
        float dirZ = sin(yaw * 0.01745f);
        float sideX = cos((yaw + 90.0f) * 0.01745f);
        float sideZ = sin((yaw + 90.0f) * 0.01745f);

        float nextCamX = camX;
        float nextCamZ = camZ;

        if (keys['W']) { nextCamX += dirX * walkSpeed; nextCamZ += dirZ * walkSpeed; }
        if (keys['S']) { nextCamX -= dirX * walkSpeed; nextCamZ -= dirZ * walkSpeed; }
        if (keys['A']) { nextCamX -= sideX * walkSpeed; nextCamZ -= sideZ * walkSpeed; }
        if (keys['D']) { nextCamX += sideX * walkSpeed; nextCamZ += sideZ * walkSpeed; }

        //  التصادم للمشي
        if (!IsCollision(nextCamX, camZ)) camX = nextCamX;
        if (!IsCollision(camX, nextCamZ)) camZ = nextCamZ;

        camY = 8.0f;
    }
}


void DrawSky(GLuint tex) {
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST); //  السماء خلف كل شيء
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
   
    glTranslatef(camX, camY, camZ);
    glScalef(300.0f, 300.0f, 300.0f);

    glBegin(GL_QUADS);
    // السقف (Top)
    glTexCoord2f(0, 1); glVertex3f(-1, 1, -1);
    glTexCoord2f(0, 0); glVertex3f(-1, 1, 1);
    glTexCoord2f(1, 0); glVertex3f(1, 1, 1);
    glTexCoord2f(1, 1); glVertex3f(1, 1, -1);

    //الحيطان
    glTexCoord2f(0, 0); glVertex3f(-1, -1, 1);
    glTexCoord2f(1, 0); glVertex3f(1, -1, 1);
    glTexCoord2f(1, 1); glVertex3f(1, 1, 1);
    glTexCoord2f(0, 1); glVertex3f(-1, 1, 1);
    // خلف
    glTexCoord2f(0, 0); glVertex3f(1, -1, -1);
    glTexCoord2f(1, 0); glVertex3f(-1, -1, -1);
    glTexCoord2f(1, 1); glVertex3f(-1, 1, -1);
    glTexCoord2f(0, 1); glVertex3f(1, 1, -1);
    // يمين
    glTexCoord2f(0, 0); glVertex3f(1, -1, 1);
    glTexCoord2f(1, 0); glVertex3f(1, -1, -1);
    glTexCoord2f(1, 1); glVertex3f(1, 1, -1);
    glTexCoord2f(0, 1); glVertex3f(1, 1, 1);
    // يسار
    glTexCoord2f(0, 0); glVertex3f(-1, -1, -1);
    glTexCoord2f(1, 0); glVertex3f(-1, -1, 1);
    glTexCoord2f(1, 1); glVertex3f(-1, 1, 1);
    glTexCoord2f(0, 1); glVertex3f(-1, 1, -1);
    glEnd();

    glPopMatrix();
    glEnable(GL_DEPTH_TEST);
}


//اضافي تحريك سيارات المعرض بالغرف
void UpdateMovement() {
    
    if (keys['E']) {
        if (currentCarID == -1) {
            for (int i = 0; i < 4; i++) {
                float dist = sqrt(pow(camX - carX[i], 2) + pow(camZ - carZ[i], 2));
                if (dist < 15.0f) {
                    currentCarID = i;
                    keys['E'] = FALSE;
                    break;
                }
            }
        }
        else {
            
            currentCarID = -1;
            camY = 5.0f;
            pitch = 0.0f; 
            keys['E'] = FALSE;
        }
    }

    if (currentCarID != -1) {
        float speed = 0.2f;
        float rotationSpeed = 0.2f;

        // 1. الدوران (A و D)
        if (keys['D']) carAngle[currentCarID] -= rotationSpeed;
        if (keys['A']) carAngle[currentCarID] += rotationSpeed;

        float angleRad = carAngle[currentCarID] * 0.01745f;

        
        if (keys['W']) {
            carX[currentCarID] -= cos(angleRad) * speed; 
            carZ[currentCarID] += sin(angleRad) * speed;
        }
        if (keys['S']) {
            carX[currentCarID] += cos(angleRad) * speed;
            carZ[currentCarID] -= sin(angleRad) * speed;
        }

        // 3. الكاميرا (Chase Camera) 
            
        float camOffsetDist = 40.0f;  
        float camOffsetHeight = 15.0f; 


        camX = carX[currentCarID] + cos(angleRad) * camOffsetDist;
        camZ = carZ[currentCarID] - sin(angleRad) * camOffsetDist;
        camY = camOffsetHeight;

      
        yaw = carAngle[currentCarID] + 180.0f;
        pitch = -15.0f; // إمالة الكاميرا للأسفل لرؤية جسم السيارة
    }
    else {

        HandleInput();
    }
}


int DrawGLScene(GLvoid) {
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    if (isNight) {
        glClearColor(0.01f, 0.01f, 0.05f, 1.0f);
    }
    else {
        glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    UpdateMovement();
    float lookX = camX + cos(pitch * 0.01745f) * cos(yaw * 0.01745f);
    float lookY = camY + sin(pitch * 0.01745f);
    float lookZ = camZ + cos(pitch * 0.01745f) * sin(yaw * 0.01745f);
    gluLookAt(camX, camY, camZ, lookX, lookY, lookZ, 0.0f, 1.0f, 0.0f);

    if (isNight) {
        GLfloat ambientLight[] = { 0.1f, 0.1f, 0.2f, 1.0f };
        GLfloat diffuseLight[] = { 0.2f, 0.2f, 0.4f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);

        GLfloat lmodel_ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
    }
    else {
        GLfloat ambientLight[] = { 0.7f, 0.7f, 0.7f, 1.0f };
        GLfloat diffuseLight[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);

        GLfloat lmodel_ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
    }

    GLfloat lightPosition[] = { 0.0f, 100.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

    glDisable(GL_LIGHTING);
    if (isNight) glColor3f(0.3f, 0.3f, 0.5f);
    else glColor3f(1.0f, 1.0f, 1.0f);
    DrawSky(tex_sky);
    glEnable(GL_LIGHTING);

    if (isOpening) {
        if (doorOffset < 20.0f) doorOffset += 0.2f;
        else isOpening = false;
    }
    if (isClosing) {
        if (doorOffset > 0.0f) doorOffset -= 0.2f;
        else isClosing = false;
    }
    DrawShowroom();


    
    glPushMatrix();
    glTranslatef(carXX, 0.0f, carZZ);  
    glRotatef(-MainCarAngle + 90.0f, 0.0f, 1.0f, 0.0f); 
    glScalef(4.0f, 4.0f, 4.0f);          
    DrawMainCar(0.8f, 0.8f, 0.8f);
    glPopMatrix();

    return TRUE;
}

// --- توابع الويندوز --- //
GLvoid ReSizeGLScene(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 500.0f);
    glMatrixMode(GL_MODELVIEW);
}

GLvoid KillGLWindow(GLvoid) {
    if (hRC) { wglMakeCurrent(NULL, NULL); wglDeleteContext(hRC); hRC = NULL; }
    if (hDC) { ReleaseDC(hWnd, hDC); hDC = NULL; }
    if (hWnd) { DestroyWindow(hWnd); hWnd = NULL; }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    //   إحداثيات الماوس
    static int lastMouseX = -1;
    static int lastMouseY = -1;

    switch (uMsg) {
    case WM_CLOSE:
        PostQuitMessage(0);
        return 0;

    case WM_KEYDOWN:
        keys[wParam] = TRUE;

        
        if (wParam == 'O' || wParam == 'o') {
            isOpening = true;
            isClosing = false;
        }
        else if (wParam == 'L' || wParam == 'l') {
            isClosing = true;
            isOpening = false;
        }

        //  فتح أبواب الغرف
        else if (wParam == 'P' || wParam == 'p') {
            float roomX[4] = { 29.0f, 29.0f, -29.0f, -29.0f };
            float roomZ[4] = { -37.0f, 22.0f, -37.0f, 22.0f };
            int closestRoom = -1;
            float minDistance = 25.0f;
            for (int i = 0; i < 4; i++) {
                float dist = sqrt(pow(camX - roomX[i], 2) + pow(camZ - roomZ[i], 2));
                if (dist < minDistance) { closestRoom = i; break; }
            }
            if (closestRoom != -1) isDoorOpen[closestRoom] = !isDoorOpen[closestRoom];
        }

        //  تبديل الليل والنهار (Q)
        else if (wParam == 'Q' || wParam == 'q') {
            isNight = !isNight;
        }

        //  ركوب وخروج من السيارة (H)
        else if (wParam == 'H' || wParam == 'h') {
            isInsideCar = !isInsideCar;
        }

        return 0;

    case WM_KEYUP:
        keys[wParam] = FALSE; 








        return 0;

    case WM_SIZE:
        ReSizeGLScene(LOWORD(lParam), HIWORD(lParam));
        return 0;

    case WM_MOUSEMOVE: {
        int width = 1024;
        int height = 768;
        ShowCursor(FALSE);
        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);

        if (mouseX == width / 2 && mouseY == height / 2) {
            lastMouseX = mouseX;
            lastMouseY = mouseY;
            return 0;
        }

        if (lastMouseX != -1 && lastMouseY != -1) {
            int deltaX = mouseX - (width / 2);
            int deltaY = mouseY - (height / 2);

            yaw += deltaX * 0.1f;
            pitch -= deltaY * 0.1f;

            if (pitch > 89.0f) pitch = 89.0f;
            if (pitch < -89.0f) pitch = -89.0f;
        }

        POINT pt = { width / 2, height / 2 };
        ClientToScreen(hWnd, &pt);
        SetCursorPos(pt.x, pt.y);

        lastMouseX = width / 2;
        lastMouseY = height / 2;
        return 0;
    }
    }
    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}
BOOL CreateGLWindow(LPCWSTR title, int width, int height, int bits, bool fullscreenflag) {
    GLuint PixelFormat;
    WNDCLASS wc;
    hInst = GetModuleHandle(NULL);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc = (WNDPROC)WndProc;
    wc.cbClsExtra = 0; wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL; wc.lpszMenuName = NULL;
    wc.lpszClassName = L"OpenGL";
    RegisterClass(&wc);
    hWnd = CreateWindowEx(WS_EX_APPWINDOW | WS_EX_WINDOWEDGE, L"OpenGL", title, WS_OVERLAPPEDWINDOW | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, 0, 0, width, height, NULL, NULL, hInst, NULL);
    static PIXELFORMATDESCRIPTOR pfd = { sizeof(PIXELFORMATDESCRIPTOR), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, (BYTE)bits, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 0, 0, PFD_MAIN_PLANE, 0, 0, 0, 0 };
    hDC = GetDC(hWnd);
    PixelFormat = ChoosePixelFormat(hDC, &pfd);
    SetPixelFormat(hDC, PixelFormat, &pfd);
    hRC = wglCreateContext(hDC);
    wglMakeCurrent(hDC, hRC);
    ShowWindow(hWnd, SW_SHOW);
    InitGL();
    return TRUE;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    MSG msg;
    if (!CreateGLWindow(L"Car Showroom 2026", 1024, 768, 16, false)) return 0;
    while (TRUE) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else {
            DrawGLScene();
            SwapBuffers(hDC);
        }
    }
    KillGLWindow();
    return (int)msg.wParam;
}