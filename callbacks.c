#include "solarsystem.h"
#include <stdlib.h> // Para exit()
#include <stdio.h> // Para rand()
#include <math.h>

void reshape(int ancho, int alto) {
    if (alto == 0) alto = 1;
    windowWidth = ancho;
    windowHeight = alto;

    float aspecto = (float)ancho / (float)alto;

    glViewport(0, 0, ancho, alto);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspecto, 0.1f, 200.0f);
    glMatrixMode(GL_MODELVIEW);
}

void teclado(unsigned char tecla, int x, int y) {
    switch(tecla) {
        case 27:  // ESC
            exit(0);
            break;
        case ' ':  // ESPACIO - pausar/reanudar
            pausado = !pausado;
            break;
        case '+':
            velocidad += 0.2f;
            break;
        case '-':
            velocidad -= 0.2f;
            if (velocidad < 0.1f) velocidad = 0.1f;
            break;
        case 'r':  // Resetear
        case 'R':
            // Resetear cámara también
            camaraTarget = 0;
            camaraRadio = 30.0f;
            camaraTheta = 0.0f;
            camaraPhi = 0.5f;

            rotacionSol = 0.0f;
            anguloTierra = 0.0f;
            rotacionTierra = 0.0f;
            anguloMarte = 0.0f;
            anguloFobos = 0.0f;
            anguloDeimos = 0.0f;
            anguloLuna = 0.0f;
            rotacionMarte = 0.0f;
            anguloMercurio = 0.0f;
            rotacionMercurio = 0.0f;
            anguloVenus = 0.0f;
            rotacionVenus = 0.0f;
            anguloJupiter = 0.0f;
            rotacionJupiter = 0.0f;
            anguloSaturno = 0.0f;
            rotacionSaturno = 0.0f;
            anguloUrano = 0.0f;
            rotacionUrano = 0.0f;
            anguloNeptuno = 0.0f;
            rotacionNeptuno = 0.0f;
            anguloPluton = 0.0f;
            rotacionPluton = 0.0f;
            anguloCaronte = 0.0f;
            anguloIo = 0.0f;
            anguloEuropa = 0.0f;
            anguloGanimedes = 0.0f;
            anguloCalisto = 0.0f;
            anguloTitan = 0.0f;
            anguloRhea = 0.0f;
            anguloIapetus = 0.0f;
            velocidad = 1.0f;
            for (int i = 0; i < NUM_ASTEROIDES; i++) {
                cinturonAsteroides[i].angulo = (float)(rand() % 360);
            }
            break;
    }

    // Solicitar redibujado para que el movimiento de la cámara sea instantáneo
    glutPostRedisplay();
}

void teclasEspeciales(int tecla, int x, int y) {
    switch(tecla) {
        case GLUT_KEY_UP:
            camaraPhi += CAMARA_VELOCIDAD;
            break;
        case GLUT_KEY_DOWN:
            camaraPhi -= CAMARA_VELOCIDAD;
            break;
        case GLUT_KEY_LEFT:
            camaraTheta -= CAMARA_VELOCIDAD;
            break;
        case GLUT_KEY_RIGHT:
            camaraTheta += CAMARA_VELOCIDAD;
            break;
        case GLUT_KEY_PAGE_UP:
            camaraRadio -= 0.5f;
            if (camaraRadio < 1.0f) camaraRadio = 1.0f; // Evitar que la cámara entre en el Sol
            break;
        case GLUT_KEY_PAGE_DOWN:
            camaraRadio += 0.5f;
            break;
    }
    // Limitar el ángulo vertical para no pasar por encima o por debajo del polo
    if (camaraPhi > 1.5f) camaraPhi = 1.5f;
    if (camaraPhi < -1.5f) camaraPhi = -1.5f;
}

void menuHandler(int opcion) {
    switch(opcion) {
        case 100: // Ver/Ocultar Orbitas
            verOrbitas = !verOrbitas;
            break;
        case 101: // Ver/Ocultar Nombres
            verNombres = !verNombres;
            break;
        case 102: // Guardar estado como...
            guardarEstadoCamaraComo();
            break;
        case 103: // Cargar estado desde...
            cargarEstadoCamaraDesde();
            break;
        default: // Seguir objeto
            camaraTarget = opcion;
            break;
    }
    glutPostRedisplay();
}