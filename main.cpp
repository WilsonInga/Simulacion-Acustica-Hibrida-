#include <GL/glut.h>
#include <iostream>
#include "cabecera.h"

using namespace std;

// --- RUTA ABSOLUTA ---
string RUTA_DATA = "C:\\Users\\wil_s\\Documents\\CodeBlocks\\Ambiente 3D v6\\Data\\";

// Variables Globales
room r;
source s1;
receptor r1;
std::vector<room::reflection> resultadosRayos;

// Visualizacion
float rotX = 20.0, rotY = -30.0, zoom = -9.0;
int lastX, lastY;
bool clicking = false;

// Variables Animación
float tiempoSimulacion = 0.0f;
bool animando = false;
float velocidadAnimacion = 0.5f;

// Fisica
int NUM_RAYOS = 90;
int MAX_REBOTES = 5;
double ENERGIA_FUENTE = 1000.0;
double ALFA_PARED = 0.2;
double DELTA_PARED = 0.15;

void CargarCubo() {
    r.NewPlanes(6);
    int triCounter = 0;
    auto setPlane = [&](int idx, point p0, point p1, point p2, point p3) {
        r.p[idx].NewPoints(4);
        r.p[idx].p[0] = p0; r.p[idx].p[1] = p1;
        r.p[idx].p[2] = p2; r.p[idx].p[3] = p3;
        r.p[idx].GenerateTriangles(idx, triCounter);
    };
    setPlane(0, point(-2,2,-2), point(2,2,-2), point(2,-2,-2), point(-2,-2,-2));
    setPlane(1, point(-2,2,2), point(-2,-2,2), point(2,-2,2), point(2,2,2));
    setPlane(2, point(-2,2,2), point(-2,2,-2), point(-2,-2,-2), point(-2,-2,2));
    setPlane(3, point(2,2,2), point(2,-2,2), point(2,-2,-2), point(2,2,-2));
    setPlane(4, point(-2,2,2), point(2,2,2), point(2,2,-2), point(-2,2,-2));
    setPlane(5, point(-2,-2,2), point(-2,-2,-2), point(2,-2,-2), point(2,-2,2));
}

void Simulacion() {
    s1.p = point(1.5, 1.5, 1.5);
    s1.eF = ENERGIA_FUENTE;
    s1.createRays(NUM_RAYOS);
    r1.p = point(0, 0, 0);
    r1.createTimeSamples(1000);

    // --- REPORTE INICIAL EN CONSOLA (RESTAURADO) ---
    double energiaPorRayo = s1.eF / (double)s1.Rays.size();

    cout << "========================================" << endl;
    cout << " REPORTE DE SIMULACION" << endl;
    cout << "========================================" << endl;
    cout << " Fuente   (XYZ): " << s1.p.x << ", " << s1.p.y << ", " << s1.p.z << endl;
    cout << " Receptor (XYZ): " << r1.p.x << ", " << r1.p.y << ", " << r1.p.z << endl;
    cout << " Distancia Lineal: " << (r1.p - s1.p).Module() << " m" << endl;
    cout << "----------------------------------------" << endl;
    cout << " Rayos Generados: " << s1.Rays.size() << endl;
    cout << " Energia Fuente:  " << s1.eF << " J" << endl;
    cout << " Energia x Rayo:  " << energiaPorRayo << " J" << endl;
    cout << "========================================" << endl << endl;

    cout << "1. Trazado de Rayos..." << endl;
    // Esto disparará el reporte de impacto si ocurre
    resultadosRayos = r.RayTracing(s1.p, s1.Rays, MAX_REBOTES, energiaPorRayo, r1, ALFA_PARED, DELTA_PARED);

    cout << "2. Simulacion Difusa..." << endl;
    r.diffSys.RunSimulation(ALFA_PARED, r1);

    cout << "3. Guardando datos..." << endl;
    r.diffSys.GuardarMatrices(RUTA_DATA);
    r1.guardarArchivo(RUTA_DATA + "DatRecep.txt");

    cout << "\n--- LISTO PARA ANIMAR ---" << endl;
    cout << "Presiona ESPACIO para iniciar animacion." << endl;
}

void drawAnimatedRays() {
    glLineWidth(2.0);
    double distMax = (V_SON * tiempoSimulacion) / 1000.0;

    for(const auto& res : resultadosRayos) {
        double distRecorrida = 0;
        glBegin(GL_LINE_STRIP);
        for(size_t k=0; k < res.r.size()-1; k++) {
            point pA = res.r[k]; point pB = res.r[k+1];
            double tramo = (pB - pA).Module();

            if (distRecorrida + tramo < distMax) {
                float ratio = (float)k / (float)MAX_REBOTES;
                glColor3f(1.0f, 1.0f - ratio, 0.0f);
                glVertex3f(pA.x, pA.y, pA.z);
                glVertex3f(pB.x, pB.y, pB.z);
                distRecorrida += tramo;
            } else {
                double falta = distMax - distRecorrida;
                if (falta > 0) {
                    vector3d dir = (pB - pA).Normalize();
                    point pFinal = pA + (dir * falta);
                    glColor3f(1.0f, 1.0f, 1.0f);
                    glVertex3f(pA.x, pA.y, pA.z);
                    glVertex3f(pFinal.x, pFinal.y, pFinal.z);
                }
                break;
            }
        }
        glEnd();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0, 0, zoom);
    glRotatef(rotX, 1, 0, 0);
    glRotatef(rotY, 0, 1, 0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.0);
    glColor4f(0.5, 0.5, 0.5, 0.3);
    for(auto& pl : r.p) {
        for(auto& t : pl.t) {
            glBegin(GL_LINE_LOOP);
            glVertex3f(t.p0.x, t.p0.y, t.p0.z);
            glVertex3f(t.p1.x, t.p1.y, t.p1.z);
            glVertex3f(t.p2.x, t.p2.y, t.p2.z);
            glEnd();
        }
    }
    glDisable(GL_BLEND);

    drawAnimatedRays();

    glPushMatrix(); glTranslatef(s1.p.x, s1.p.y, s1.p.z);
    glColor3f(1, 0, 0); glutSolidSphere(0.1, 10, 10); glPopMatrix();

    glPushMatrix(); glTranslatef(r1.p.x, r1.p.y, r1.p.z);
    glColor3f(0, 0.5, 1); glutSolidSphere(0.2, 10, 10); glPopMatrix();

    glutSwapBuffers();
}

void update(int value) {
    if (animando) {
        tiempoSimulacion += velocidadAnimacion;
        if (tiempoSimulacion > 50.0f) { }
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == ' ') animando = !animando;
    if (key == 'r' || key == 'R') {
        tiempoSimulacion = 0;
        animando = true;
    }
}

void mouse(int button, int state, int x, int y) {
    if (button == 3) zoom += 0.5;
    if (button == 4) zoom -= 0.5;
    if (button == GLUT_LEFT_BUTTON) { clicking = (state == GLUT_DOWN); lastX = x; lastY = y; }
    glutPostRedisplay();
}

void motion(int x, int y) {
    if(clicking) { rotY+=(x-lastX); rotX+=(y-lastY); lastX=x; lastY=y; glutPostRedisplay(); }
}

int main(int argc, char** argv) {
    CargarCubo();
    Simulacion();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Simulacion Completa");
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05, 0.05, 0.05, 1.0);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(45.0, 800.0/600.0, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}
