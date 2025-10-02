#include "solarsystem.h"
#include <stdio.h>
#include <math.h>

extern GLUquadric* quad; // Usar el objeto quadric global

void dibujarEsfera(float radio, int meridianos, int paralelos) {
    // glutSolidSphere no genera coordenadas de textura, por eso se veía un color sólido.
    gluSphere(quad, radio, meridianos, paralelos);
}

void dibujarCinturonAsteroides() {
    glPushMatrix();

    for (int i = 0; i < NUM_ASTEROIDES; i++) {
        glPushMatrix();

        // Mover el asteroide a su posición orbital
        glRotatef(cinturonAsteroides[i].angulo, 0.0f, 1.0f, 0.0f);
        glTranslatef(cinturonAsteroides[i].radioOrbita, cinturonAsteroides[i].altura, 0.0f);

        // Aplicar la rotación propia del asteroide
        glRotatef(cinturonAsteroides[i].rotacionAngulo, cinturonAsteroides[i].rotacionEjeX, cinturonAsteroides[i].rotacionEjeY, cinturonAsteroides[i].rotacionEjeZ);

        // Escalar la esfera unitaria al tamaño del asteroide
        glScalef(cinturonAsteroides[i].tamano, cinturonAsteroides[i].tamano, cinturonAsteroides[i].tamano);

        glColor3f(1.0f, 1.0f, 1.0f); // Color base blanco para que la textura se vea bien

        // Llamar a la display list apropiada
        switch(cinturonAsteroides[i].texturaIndex) {
            case 0: glCallList(dlAsteroide1); break;
            case 1: glCallList(dlAsteroide2); break;
            case 2: glCallList(dlAsteroide3); break;
        }
        glPopMatrix();
    }

    glPopMatrix();
}

void dibujarCinturonKuiper() {
    glPushMatrix();

    for (int i = 0; i < NUM_ASTEROIDES_KUIPER; i++) {
        glPushMatrix();

        // Mover el objeto a su posición orbital
        glRotatef(cinturonKuiper[i].angulo, 0.0f, 1.0f, 0.0f);
        glTranslatef(cinturonKuiper[i].radioOrbita, cinturonKuiper[i].altura, 0.0f);

        // Aplicar la rotación propia del objeto
        glRotatef(cinturonKuiper[i].rotacionAngulo, cinturonKuiper[i].rotacionEjeX, cinturonKuiper[i].rotacionEjeY, cinturonKuiper[i].rotacionEjeZ);

        // Escalar la esfera unitaria al tamaño del objeto
        glScalef(cinturonKuiper[i].tamano, cinturonKuiper[i].tamano, cinturonKuiper[i].tamano);

        glColor3f(1.0f, 1.0f, 1.0f); // Color base blanco

        // Llamar a la display list apropiada
        switch(cinturonKuiper[i].texturaIndex) {
            case 0: glCallList(dlAsteroide1); break;
            case 1: glCallList(dlAsteroide2); break;
            case 2: glCallList(dlAsteroide3); break;
        }
        glPopMatrix();
    }

    glPopMatrix();
}

void dibujarSkybox(float targetX, float targetY, float targetZ) {
    glPushMatrix();
    // El skybox se mueve con la cámara para que siempre la rodee
    float camX = camaraRadio * sin(camaraTheta) * cos(camaraPhi);
    float camY = camaraRadio * sin(camaraPhi);
    float camZ = camaraRadio * cos(camaraTheta) * cos(camaraPhi);
    glTranslatef(targetX + camX, targetY + camY, targetZ + camZ);

    glEnable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST); // El skybox siempre está detrás de todo
    glColor3f(brilloEstrellas, brilloEstrellas, brilloEstrellas);

    float s = 100.0f; // Tamaño del skybox

    // Cara frontal
    glBindTexture(GL_TEXTURE_2D, skybox_ft);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(-s, -s, -s);
        glTexCoord2f(1, 0); glVertex3f( s, -s, -s);
        glTexCoord2f(1, 1); glVertex3f( s,  s, -s);
        glTexCoord2f(0, 1); glVertex3f(-s,  s, -s);
    glEnd();

    // Cara trasera
    glBindTexture(GL_TEXTURE_2D, skybox_bk);
    glBegin(GL_QUADS);
        glTexCoord2f(1, 0); glVertex3f(-s, -s,  s);
        glTexCoord2f(0, 0); glVertex3f( s, -s,  s);
        glTexCoord2f(0, 1); glVertex3f( s,  s,  s);
        glTexCoord2f(1, 1); glVertex3f(-s,  s,  s);
    glEnd();

    // Cara superior
    glBindTexture(GL_TEXTURE_2D, skybox_up);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 1); glVertex3f(-s,  s, -s);
        glTexCoord2f(0, 0); glVertex3f(-s,  s,  s);
        glTexCoord2f(1, 0); glVertex3f( s,  s,  s);
        glTexCoord2f(1, 1); glVertex3f( s,  s, -s);
    glEnd();

    // Cara inferior
    glBindTexture(GL_TEXTURE_2D, skybox_dn);
    glBegin(GL_QUADS);
        glTexCoord2f(1, 1); glVertex3f(-s, -s, -s);
        glTexCoord2f(0, 1); glVertex3f( s, -s, -s);
        glTexCoord2f(0, 0); glVertex3f( s, -s,  s);
        glTexCoord2f(1, 0); glVertex3f(-s, -s,  s);
    glEnd();

    // Cara derecha
    glBindTexture(GL_TEXTURE_2D, skybox_rt);
    glBegin(GL_QUADS);
        glTexCoord2f(1, 0); glVertex3f( s, -s, -s);
        glTexCoord2f(1, 1); glVertex3f( s,  s, -s);
        glTexCoord2f(0, 1); glVertex3f( s,  s,  s);
        glTexCoord2f(0, 0); glVertex3f( s, -s,  s);
    glEnd();

    // Cara izquierda
    glBindTexture(GL_TEXTURE_2D, skybox_lf);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(-s, -s, -s);
        glTexCoord2f(0, 1); glVertex3f(-s,  s, -s);
        glTexCoord2f(1, 1); glVertex3f(-s,  s,  s);
        glTexCoord2f(1, 0); glVertex3f(-s, -s,  s);
    glEnd();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void dibujarAnillo(float radioInterior, float radioExterior, int segmentos) {
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0, 1.0, 0.0); // Normal hacia arriba para que la luz incida correctamente
    for (int i = 0; i <= segmentos; i++) {
        float angulo = (float)i / (float)segmentos * 2.0f * 3.14159f;
        float x, z;

        // Vértice exterior
        x = cos(angulo) * radioExterior;
        z = sin(angulo) * radioExterior;
        glTexCoord2f(1.0f, (float)i / segmentos); // U=1 (borde exterior), V va de 0 a 1
        glVertex3f(x, 0.0f, z);

        // Vértice interior
        x = cos(angulo) * radioInterior;
        z = sin(angulo) * radioInterior;
        glTexCoord2f(0.0f, (float)i / segmentos); // U=0 (borde interior), V va de 0 a 1
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
}

void dibujarOrbita(float radio_a, float radio_b, float inclinacion, float rotX, float rotY, float rotZ, float r, float g, float b, float alpha) {
    glPushMatrix();
        glRotatef(inclinacion, rotX, rotY, rotZ);
        glColor4f(r, g, b, alpha);
        glDisable(GL_LIGHTING);
        glBegin(GL_LINE_LOOP);
        for(int i = 0; i < 360; i++) {
            float anguloRad = i * 3.14159f / 180.0f;
            float x = cos(anguloRad) * radio_a;
            float z = sin(anguloRad) * radio_b;
            glVertex3f(x, 0.0f, z);
        }
        glEnd();
        glEnable(GL_LIGHTING);
    glPopMatrix();
}

void dibujarColaCometaCurva(float longitud, float base, float curvatura) {
    int segmentos = 20;
    float anchoActual = base;

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segmentos; i++) {
        float t = (float)i / segmentos; // 0.0 a 1.0

        // Posición a lo largo de la cola
        float x = t * longitud;
        // La curvatura se aplica en el eje z (perpendicular a la longitud)
        float z = curvatura * t * t;

        // El ancho de la cola disminuye
        anchoActual = base * (1.0f - t);

        // Vértices superior e inferior del segmento
        // La normal apunta hacia arriba para una iluminación básica
        glNormal3f(0.0f, 1.0f, 0.0f);
        // El color se desvanece hacia el final de la cola
        glColor4f(1.0f, 1.0f, 0.8f, 0.25f * (1.0f - t));
        glVertex3f(x, anchoActual, z);  // Vértice superior
        glVertex3f(x, -anchoActual, z); // Vértice inferior
    }
    glEnd();
}

void dibujarNubeOort() {
    glPushMatrix();
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE); // Blending aditivo para un efecto de brillo

    // Para que los puntos no se hagan más pequeños con la distancia,
    // podrías desactivar la prueba de profundidad, pero es mejor dejarlos en el fondo.
    glPointSize(1.2f);

    // Pre-calcular el parpadeo para no hacerlo 10000 veces por frame
    float tiempo = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    float parpadeoBase = sin(tiempo * 0.5f) * 0.1f;

    glBegin(GL_POINTS);
    for (int i = 0; i < NUM_OORT_POINTS; i++) {
        // Hacer que los puntos parpadeen sutilmente
        float alfa = nubeOort[i].brillo + parpadeoBase + sin(tiempo * (0.5f + (i % 100) / 100.0f)) * 0.1f;
        glColor4f(0.9f, 0.9f, 1.0f, alfa); // Blanco azulado
        glVertex3f(nubeOort[i].x, nubeOort[i].y, nubeOort[i].z);
    }
    glEnd();

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void dibujarTexto3D(float x, float y, float z, const char* texto, float alpha) {
    if (alpha <= 0.0f) return; // No dibujar si es totalmente transparente

    // Dibuja texto en una posición 3D. El texto siempre mira a la cámara.
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST); // Dibujar siempre encima
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(1.0f, 1.0f, 1.0f, alpha); // Color blanco con transparencia
    glRasterPos3f(x, y, z);
    while (*texto) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *texto);
        texto++;
    }
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void dibujarSonda(Sonda* sonda) {
    // Dibuja una representación mejorada de la sonda Voyager
    glPushMatrix();
        // Posicionar la sonda
        glTranslatef(sonda->posX, sonda->posY, sonda->posZ);

        // Orientar la sonda para que la antena apunte hacia el Sol (origen)
        float pitch = -atan2(sonda->posY, sqrt(sonda->posX*sonda->posX + sonda->posZ*sonda->posZ)) * 180.0f / 3.14159f;
        glRotatef(sonda->rotAngle, 0.0f, 1.0f, 0.0f); // Yaw
        glRotatef(pitch, 1.0f, 0.0f, 0.0f); // Pitch

        // Antena parabólica (cono ancho y plano)
        glPushMatrix();
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaVoyager);
            glColor3f(1.0f, 1.0f, 1.0f); // Usar color blanco para que la textura se vea bien
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            gluDisk(quad, 0, 0.4, 20, 1); // Usar un disco para la antena
            glDisable(GL_TEXTURE_2D);

            // Sub-reflector de la antena
            glColor3f(0.8f, 0.8f, 0.8f);
            glTranslatef(0.0f, 0.0f, -0.1f);
            dibujarEsfera(0.05, 10, 10);
        glPopMatrix();

        // Cuerpo principal (bus decagonal, aproximado con un cilindro)
        glPushMatrix();
            glColor3f(0.5f, 0.5f, 0.5f); // Color gris oscuro para el cuerpo
            glTranslatef(0.0f, -0.1f, 0.0f);
            gluCylinder(quad, 0.2, 0.2, 0.2, 10, 1); // Cilindro con 10 caras
        glPopMatrix();

        // Brazo del magnetómetro (largo y delgado)
        glPushMatrix();
            glColor3f(0.8f, 0.8f, 0.8f); // Color metálico
            glRotatef(135.0f, 0.0f, 1.0f, 0.0f);
            gluCylinder(quad, 0.01, 0.01, 1.5, 8, 1);
        glPopMatrix();

        // Brazo del generador de radioisótopos (RTG)
        glPushMatrix();
            glColor3f(0.6f, 0.6f, 0.6f);
            glRotatef(-45.0f, 0.0f, 1.0f, 0.0f);
            gluCylinder(quad, 0.02, 0.02, 0.5, 8, 1);
            // El generador RTG al final del brazo
            glTranslatef(0.0f, 0.0f, 0.5f);
            glColor3f(0.4f, 0.4f, 0.4f);
            dibujarEsfera(0.05, 10, 10);
        glPopMatrix();
    glPopMatrix();
}

void dibujarTexto(float x, float y, const char* texto) {
    glRasterPos2f(x, y);
    while (*texto) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *texto);
        texto++;
    }
}

void dibujarHUD() {
    // Cambiar a modo de proyección ortográfica para dibujar en 2D
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Deshabilitar la prueba de profundidad para dibujar el HUD 2D correctamente
    glDisable(GL_DEPTH_TEST);
    
    glDisable(GL_LIGHTING); // Deshabilitar iluminación para el texto

    char buffer[100];
    float current_y = windowHeight - 20;

    // Texto para "Siguiendo a:"
    glColor3f(1.0f, 1.0f, 1.0f); // Color blanco para el texto
    sprintf(buffer, "Siguiendo a: %s", nombresPlanetas[camaraTarget]);
    dibujarTexto(10, current_y, buffer);
    current_y -= 20; // Mover hacia abajo para la siguiente línea

    // Mostrar la velocidad de la simulación
    sprintf(buffer, "Velocidad: %.1fx", velocidad);
    dibujarTexto(10, current_y, buffer);

    // Mostrar información del objeto seleccionado
    // Diámetro
    sprintf(buffer, "Diametro: %.0f km", diametros[camaraTarget]);
    dibujarTexto(10, 35, buffer);

    // Dato curioso
    sprintf(buffer, "Dato curioso: %s", datosCuriosos[camaraTarget]);
    dibujarTexto(10, 15, buffer);

    if (pausado) {
        glColor3f(1.0f, 1.0f, 0.0f); // Color amarillo para "PAUSADO"
        dibujarTexto(windowWidth / 2.0f - 30, windowHeight - 20, "PAUSADO");
    }

    glEnable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    // Volver a habilitar la prueba de profundidad para el resto de la escena 3D
    glEnable(GL_DEPTH_TEST);
}