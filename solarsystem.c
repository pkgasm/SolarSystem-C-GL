#include "solarsystem.h"
#include <stdio.h>
#include <math.h>

// --- Definición de Variables Globales ---

// Ángulos de rotación y traslación
float anguloTierra = 0.0f;
float anguloEstela = 0.0f;
float rotacionNubes = 0.0f;
float rotacionTierra = 0.0f;
float anguloLuna = 0.0f;
float anguloMarte = 0.0f;
float anguloFobos = 0.0f;
float anguloDeimos = 0.0f;
float rotacionMarte = 0.0f;
float anguloMercurio = 0.0f;
float rotacionMercurio = 0.0f;
float anguloVenus = 0.0f;
float rotacionVenus = 0.0f;
float anguloJupiter = 0.0f;
float rotacionJupiter = 0.0f;
float anguloSaturno = 0.0f;
float rotacionSaturno = 0.0f;
float anguloUrano = 0.0f;
float rotacionUrano = 0.0f;
float anguloNeptuno = 0.0f;
float rotacionNeptuno = 0.0f;
float anguloPluton = 0.0f;
float rotacionPluton = 0.0f;
float anguloCaronte = 0.0f;
float rotacionCaronte = 0.0f;

// Sol
float rotacionSol = 0.0f;
float pulsoSol = 0.0f;
float brilloEstrellas = 1.0f;

// Lunas de los gigantes gaseosos
float anguloIo = 0.0f, anguloEuropa = 0.0f, anguloGanimedes = 0.0f, anguloCalisto = 0.0f;
float anguloTitan = 0.0f, anguloRhea = 0.0f, anguloIapetus = 0.0f;

// Cámara orbital
float camaraRadio = 30.0f;
float camaraTheta = 0.0f;
float camaraPhi = 0.5f;
const float CAMARA_VELOCIDAD = 0.05f;

int camaraTarget = 0;

// HUD
int windowWidth = 800;
int windowHeight = 600;
const char* nombresPlanetas[] = {
    "Sol", "Mercurio", "Venus", "Tierra", "Marte", "Jupiter", "Saturno", "Urano", "Neptuno",
    // Lunas
    "Luna", "Io", "Europa", "Ganimedes", "Calisto", // Lunas de Tierra y Júpiter
    "Titan", "Rea", "Japeto", // Lunas de Saturno
    "Cometa", // ID 17
    "Pluton", // ID 18
    "Caronte", // ID 19
    "Voyager 1", // ID 20
    "Fobos", // ID 21
    "Deimos" // ID 22
};

// Datos para el HUD (diámetros en km)
const float diametros[] = {
    1392700, // Sol
    4879,    // Mercurio
    12104,   // Venus
    12742,   // Tierra
    6779,    // Marte
    139820,  // Jupiter
    116460,  // Saturno
    50724,   // Urano
    49244,   // Neptuno
    3474,    // Luna
    3643,    // Io
    3122,    // Europa
    5268,    // Ganimedes
    4821,    // Calisto
    5150,    // Titan
    1528,    // Rea
    1470,    // Japeto
    10,      // Cometa (núcleo)
    2376,    // Pluton
    1212,    // Caronte
    0,       // Voyager (no aplica)
    22,      // Fobos
    12       // Deimos
};

const char* datosCuriosos[] = {
    "Contiene el 99.86% de la masa del sistema solar.", // Sol
    "Un anio aqui dura solo 88 dias terrestres.",      // Mercurio
    "Gira en direccion opuesta a la mayoria de planetas.", // Venus
    "El unico planeta conocido con vida.",              // Tierra
    "Tiene el volcan mas grande del sistema solar: el Monte Olimpo.", // Marte
    "Su Gran Mancha Roja es una tormenta mas grande que la Tierra.", // Jupiter
    "Sus anillos estan hechos de hielo y roca.",       // Saturno
    "Gira de lado, con una inclinacion de 98 grados.", // Urano
    "Tiene los vientos mas rapidos del sistema solar.", // Neptuno
    "No tiene atmosfera.",                              // Luna
    "El objeto con mas actividad volcanica del sistema solar.", // Io
    "Se cree que tiene un oceano de agua liquida bajo su superficie helada.", // Europa
    "La luna mas grande del sistema solar, mas grande que Mercurio.", // Ganimedes
    "Uno de los objetos con mas crateres del sistema solar.", // Calisto
    "La unica luna con una atmosfera densa.",           // Titan
    "Su baja densidad sugiere que esta compuesta en un 75% por hielo.", // Rea
    "Tiene una cara brillante y otra oscura.",          // Japeto
    "Hecho de hielo, polvo y roca. Su cola puede medir millones de km.", // Cometa
    "Su orbita es tan excentrica que a veces esta mas cerca del Sol que Neptuno.", // Pluton
    "Es tan grande que el centro de masas con Pluton esta fuera de este.", // Caronte
    "Lanzada en 1977, es el objeto humano mas alejado de la Tierra.", // Voyager 1
    "Orbita tan cerca de Marte que sale y se pone dos veces al dia.", // Fobos
    "Es uno de los objetos mas oscuros del sistema solar, refleja muy poca luz." // Deimos
};

// Control de velocidad
float velocidad = 1.0f;
int pausado = 0;

// Control de visibilidad (1 = visible, 0 = oculto)
int verOrbitas = 1;
int verNombres = 1;

// Texturas
GLuint skybox_ft, skybox_bk, skybox_lf, skybox_rt, skybox_up, skybox_dn;
GLuint texturaSol, texturaMercurio, texturaVenus, texturaTierra, texturaMarte,
       texturaJupiter, texturaSaturno, texturaUrano, texturaNeptuno, texturaAnillosSaturno, texturaSolGlow, texturaCometa, texturaPluton, texturaCaronte, texturaAsteroide1, texturaAsteroide2, texturaAsteroide3, texturaVoyager, texturaTierraNoche, texturaTierraNubes, texturaTierraAtmosfera, texturaFobos, texturaDeimos,
       texturaIo, texturaEuropa, texturaGanimedes, texturaCalisto, texturaTitan, texturaLuna, texturaRhea, texturaIapetus;

// Display Lists
GLuint dlAsteroide1, dlAsteroide2, dlAsteroide3;

// Objeto Quadric
GLUquadric* quad;

// Cinturón de asteroides
Asteroide cinturonAsteroides[NUM_ASTEROIDES];

// Cinturón de Kuiper
Asteroide cinturonKuiper[NUM_ASTEROIDES_KUIPER];

// Nube de Oort
OortPoint nubeOort[NUM_OORT_POINTS];

// Sonda Voyager
Sonda voyager1;

// Cometa
Cometa miCometa;

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float anguloRad, radio_a, radio_b, x, z;

    // Calcular la posición del objeto que la cámara sigue
    float targetX = 0.0f, targetY = 0.0f, targetZ = 0.0f;

    if (camaraTarget > 0) {
        switch(camaraTarget) {
            // Planetas
            case 1: anguloRad = anguloMercurio * 3.14159f/180.f; radio_a=4.0f; radio_b=3.8f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            case 2: anguloRad = anguloVenus * 3.14159f/180.f; radio_a=6.0f; radio_b=5.95f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            case 3: anguloRad = anguloTierra * 3.14159f/180.f; radio_a=8.0f; radio_b=7.9f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            case 4: anguloRad = anguloMarte * 3.14159f/180.f; radio_a=12.0f; radio_b=11.5f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            case 5: anguloRad = anguloJupiter * 3.14159f/180.f; radio_a=18.0f; radio_b=17.7f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            case 6: anguloRad = anguloSaturno * 3.14159f/180.f; radio_a=25.0f; radio_b=24.5f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            case 7: anguloRad = anguloUrano * 3.14159f/180.f; radio_a=30.0f; radio_b=29.8f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            case 8: anguloRad = anguloNeptuno * 3.14159f/180.f; radio_a=35.0f; radio_b=34.9f; targetX=cos(anguloRad)*radio_a; targetZ=sin(anguloRad)*radio_b; break;
            // Lunas
            case 9: // Luna (Tierra)
                anguloRad = anguloTierra * 3.14159f/180.f; radio_a=8.0f; radio_b=7.9f;
                targetX = cos(anguloRad)*radio_a; targetZ = sin(anguloRad)*radio_b; // Posición de la Tierra
                anguloRad = anguloLuna * 3.14159f/180.f;
                targetX += cos(anguloRad) * 1.2f; targetZ += sin(anguloRad) * 1.2f; // Añadir pos de la Luna
                break;
            case 10: case 11: case 12: case 13: // Lunas de Júpiter
                anguloRad = anguloJupiter * 3.14159f/180.f; radio_a=18.0f; radio_b=17.7f;
                targetX = cos(anguloRad)*radio_a; targetZ = sin(anguloRad)*radio_b; // Posición de Júpiter
                if (camaraTarget == 10) { anguloRad = anguloIo * 3.14159f/180.f; radio_a=2.0f; radio_b=1.9f; }
                if (camaraTarget == 11) { anguloRad = anguloEuropa * 3.14159f/180.f; radio_a=2.5f; radio_b=2.45f; }
                if (camaraTarget == 12) { anguloRad = anguloGanimedes * 3.14159f/180.f; radio_a=3.2f; radio_b=3.1f; }
                if (camaraTarget == 13) { anguloRad = anguloCalisto * 3.14159f/180.f; radio_a=4.0f; radio_b=3.9f; }
                targetX += cos(anguloRad)*radio_a; targetZ += sin(anguloRad)*radio_b;
                break;
            case 14: case 15: case 16: // Lunas de Saturno
                anguloRad = anguloSaturno * 3.14159f/180.f; radio_a=25.0f; radio_b=24.5f;
                targetX = cos(anguloRad)*radio_a; targetZ = sin(anguloRad)*radio_b; // Posición de Saturno
                if (camaraTarget == 14) { anguloRad = anguloTitan * 3.14159f/180.f; radio_a=3.0f; radio_b=2.9f; }
                if (camaraTarget == 15) { anguloRad = anguloRhea * 3.14159f/180.f; radio_a=3.5f; radio_b=3.4f; }
                if (camaraTarget == 16) { anguloRad = anguloIapetus * 3.14159f/180.f; radio_a=5.0f; radio_b=4.8f; }
                targetX += cos(anguloRad)*radio_a; targetZ += sin(anguloRad)*radio_b;
                break;
            case 17: // Cometa
            {
                float cometaX_plano = miCometa.x;
                float cometaZ_plano = miCometa.z; // y luego se inclina
                float inclRad = miCometa.inclinacion * 3.14159f / 180.0f;
                targetX = cometaX_plano;
                targetY = cometaZ_plano * sin(inclRad);
                targetZ = cometaZ_plano * cos(inclRad);
            }
                break;
            case 18: // Plutón
            {
                // Replicar la transformación de la órbita de Plutón
                float pluton_a = 45.0f, pluton_b = 38.0f;
                float anguloPlutonRad = anguloPluton * 3.14159f / 180.0f;
                float plutonX_plano = cos(anguloPlutonRad) * pluton_a;
                float plutonZ_plano = sin(anguloPlutonRad) * pluton_b;
                float inclRad = 17.16f * 3.14159f / 180.0f;
                // Replicar la rotación glRotatef(17.16f, 1.0f, 0.0f, 0.2f);
                // Esto es una rotación alrededor de un eje arbitrario (1.0, 0.0, 0.2)
                // Para simplificar y que coincida, usaremos la misma inclinación que el cometa
                targetX = plutonX_plano; // La rotación es principalmente en el eje X
                targetY = plutonZ_plano * sin(inclRad); // Componente Y de la inclinación
                targetZ = plutonZ_plano * cos(inclRad); // Componente Z de la inclinación
            }
                break;
            case 19: // Caronte
            {
                // Posición de Plutón primero
                float pluton_a = 45.0f, pluton_b = 38.0f;
                float anguloPlutonRad = anguloPluton * 3.14159f / 180.0f;
                float plutonX_plano = cos(anguloPlutonRad) * pluton_a;
                float plutonZ_plano = sin(anguloPlutonRad) * pluton_b;
                float inclRad = 17.16f * 3.14159f / 180.0f;
                targetX = plutonX_plano; // Posición de Plutón en su plano orbital
                targetY = plutonZ_plano * sin(inclRad); // Aplicar inclinación
                targetZ = plutonZ_plano * cos(inclRad);
                // Añadir la posición de Caronte relativa a Plutón
                // La órbita de Caronte también está en el plano inclinado de Plutón
                float anguloCaronteRad = anguloCaronte * 3.14159f / 180.0f;
                float caronte_dist = 0.8f; // Distancia orbital de Caronte
                float caronte_x_rel = cos(anguloCaronteRad) * caronte_dist;
                float caronte_z_rel = sin(anguloCaronteRad) * caronte_dist;

                // Aplicar la misma inclinación a la posición relativa de Caronte
                targetX += caronte_x_rel;
                targetY += caronte_z_rel * sin(inclRad);
                targetZ += caronte_z_rel * cos(inclRad);
            }
                break;
            case 20: // Voyager 1
                targetX = voyager1.posX;
                targetY = voyager1.posY;
                targetZ = voyager1.posZ;
                break;
            case 21: case 22: // Lunas de Marte
                anguloRad = anguloMarte * 3.14159f/180.f; radio_a=12.0f; radio_b=11.5f;
                targetX = cos(anguloRad)*radio_a; targetZ = sin(anguloRad)*radio_b; // Posición de Marte
                if (camaraTarget == 21) { // Fobos
                    anguloRad = anguloFobos * 3.14159f/180.f; radio_a=0.6f; radio_b=0.6f;
                }
                if (camaraTarget == 22) { // Deimos
                    anguloRad = anguloDeimos * 3.14159f/180.f; radio_a=0.9f; radio_b=0.9f;
                }
                targetX += cos(anguloRad)*radio_a;
                targetZ += sin(anguloRad)*radio_b;
                break;
        }
    }
    float camX = camaraRadio * sin(camaraTheta) * cos(camaraPhi);
    float camY = camaraRadio * sin(camaraPhi);
    float camZ = camaraRadio * cos(camaraTheta) * cos(camaraPhi);
    gluLookAt(targetX + camX, targetY + camY, targetZ + camZ,
              targetX, targetY, targetZ,
              0.0, 1.0, 0.0);

    // --- Vectores de Billboard ---
    // Extraer los vectores de la cámara una vez para todos los billboards
    float modelview_f[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, modelview_f);
    float camRight[3] = {modelview_f[0], modelview_f[4], modelview_f[8]};
    float camUp[3] = {modelview_f[1], modelview_f[5], modelview_f[9]};

    // Calcular la transparencia de las órbitas basada en el zoom de la cámara
    float orbitAlpha = 1.0f;
    const float minFadeDist = 40.0f;
    const float maxFadeDist = 80.0f;

    if (camaraRadio > maxFadeDist) {
        orbitAlpha = 0.0f;
    } else if (camaraRadio > minFadeDist) {
        orbitAlpha = 1.0f - (camaraRadio - minFadeDist) / (maxFadeDist - minFadeDist);
    }

    // Dibujar el skybox primero
    dibujarSkybox(targetX, targetY, targetZ);

    // Dibujar la Nube de Oort
    dibujarNubeOort();

    // Posicin de la luz en el Sol
    GLfloat posicionLuz[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, posicionLuz);

    // DIBUJAR HALO DEL SOL (BILLBOARD)
    glPushMatrix();
        // El halo no debe ser afectado por la iluminación, debe brillar por sí mismo.
        glDisable(GL_LIGHTING);
        // Habilitar blending para la transparencia del halo.
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE); // Usar GL_ONE para un efecto de brillo aditivo

        // Deshabilitar la escritura en el buffer de profundidad para que el halo no tape los planetas
        glDepthMask(GL_FALSE);

        // Para hacer que el quad siempre mire a la cámara (billboarding),
        // extraemos los vectores "derecha" y "arriba" de la matriz de la cámara.
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaSolGlow);

        // Mapear el pulso de [-1, 1] a [0, 1]
        float factorPulso = (pulsoSol + 1.0f) / 2.0f;
        // Modular el color y el tamaño con el factor de pulso
        glColor4f(1.0f, 0.9f, 0.5f, 0.7f + factorPulso * 0.2f); // Opacidad pulsa entre 0.7 y 0.9
        float haloSize = 5.0f + factorPulso * 0.5f; // Tamaño pulsa entre 5.0 y 5.5

        glBegin(GL_QUADS);
            glTexCoord2f(0,0); glVertex3f(-camRight[0]*haloSize - camUp[0]*haloSize, -camRight[1]*haloSize - camUp[1]*haloSize, -camRight[2]*haloSize - camUp[2]*haloSize);
            glTexCoord2f(1,0); glVertex3f( camRight[0]*haloSize - camUp[0]*haloSize,  camRight[1]*haloSize - camUp[1]*haloSize,  camRight[2]*haloSize - camUp[2]*haloSize);
            glTexCoord2f(1,1); glVertex3f( camRight[0]*haloSize + camUp[0]*haloSize,  camRight[1]*haloSize + camUp[1]*haloSize,  camRight[2]*haloSize + camUp[2]*haloSize);
            glTexCoord2f(0,1); glVertex3f(-camRight[0]*haloSize + camUp[0]*haloSize, -camRight[1]*haloSize + camUp[1]*haloSize, -camRight[2]*haloSize + camUp[2]*haloSize);
        glEnd();

        // Volver a habilitar la escritura en el buffer de profundidad para el resto de la escena
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND); // Restaurar el modo de mezcla
    glPopMatrix();

    // DIBUJAR EL SOL
    glPushMatrix();
        glDisable(GL_LIGHTING); // El Sol emite luz, no la recibe
        // Inclinación axial del Sol (aprox. 7.25 grados)
        glRotatef(7.25f, 1.0f, 0.0f, 0.0f);
        glRotatef(rotacionSol, 0.0f, 1.0f, 0.0f);
        // Corregir la orientación de la textura para alinear los polos
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaSol);
        dibujarEsfera(2.0, 30, 30);    // Radio 2.0
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_LIGHTING);
    glPopMatrix();

    // DIBUJAR EL COMETA Y SU ÓRBITA
    glPushMatrix();
    if (verOrbitas) {
        // Aplicar transformaciones de la órbita
        glRotatef(miCometa.rotacionOrbitaY, 0.0f, 1.0f, 0.0f);
        glRotatef(miCometa.inclinacion, 1.0f, 0.0f, 0.0f);

        // Dibujar la órbita del cometa
        glColor4f(0.5f, 0.8f, 0.9f, orbitAlpha * 0.5f); // Color cian para la órbita
        glDisable(GL_LIGHTING);
        glBegin(GL_LINE_LOOP);
        for(int i = 0; i < 360; i++) {
            anguloRad = i * 3.14159f / 180.0f;
            x = cos(anguloRad) * miCometa.radio_a;
            z = sin(anguloRad) * miCometa.radio_b;
            glVertex3f(x, 0.0f, z);
        }
        glEnd();
        glEnable(GL_LIGHTING);
    } else {
        // Si las órbitas no son visibles, aún necesitamos las transformaciones para el cometa
        glRotatef(miCometa.rotacionOrbitaY, 0.0f, 1.0f, 0.0f);
        glRotatef(miCometa.inclinacion, 1.0f, 0.0f, 0.0f);
    }

        // Dibujar el cometa (núcleo)
        glPushMatrix();
            glTranslatef(miCometa.x, 0.0f, miCometa.z); // Usar posición precalculada
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaCometa);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(miCometa.tamano, 10, 10);
            glDisable(GL_TEXTURE_2D);

            // Dibujar la cola del cometa
            glPushMatrix();
                // Para que la cola apunte en dirección opuesta al Sol, necesitamos la posición 3D real del cometa.
                // Esta posición ya la calculamos para el seguimiento de la cámara.
                float cometaX_mundo, cometaY_mundo, cometaZ_mundo;
                float inclRad = miCometa.inclinacion * 3.14159f / 180.0f;

                cometaX_mundo = miCometa.x;
                cometaY_mundo = miCometa.z * sin(inclRad);
                cometaZ_mundo = miCometa.z * cos(inclRad);

                // Calculamos el ángulo en el plano XZ (yaw) y el ángulo vertical (pitch)
                float yaw = atan2(cometaZ_mundo, cometaX_mundo) * 180.0f / 3.14159f;
                float pitch = atan2(cometaY_mundo, sqrt(cometaX_mundo*cometaX_mundo + cometaZ_mundo*cometaZ_mundo)) * 180.0f / 3.14159f;
                glRotatef(yaw, 0.0f, 1.0f, 0.0f);
                glRotatef(pitch, 0.0f, 0.0f, 1.0f);

                // La longitud de la cola es mayor cuando está cerca del Sol
                float distAlSol = sqrt(miCometa.x*miCometa.x + miCometa.y*miCometa.y + miCometa.z*miCometa.z);
                float longitudCola = 150.0f / (distAlSol * distAlSol); // Inversamente proporcional al cuadrado de la distancia
                if (longitudCola > 15.0f) longitudCola = 15.0f; // Limitar longitud máxima

                // --- Dibujar la cola de polvo (más ancha y amarillenta) ---
                glDisable(GL_LIGHTING);
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                // Usar la nueva función para la cola de polvo curva
                dibujarColaCometaCurva(longitudCola * 0.8f, 0.2f, 2.0f);

                // --- Dibujar la cola de iones (más estrecha y azulada) ---
                // Usamos blending aditivo para que brille
                glBlendFunc(GL_SRC_ALPHA, GL_ONE);
                // Color azulado brillante
                glColor4f(0.6f, 0.8f, 1.0f, 0.6f);
                // Un cono más estrecho y largo
                glutSolidCone(0.08f, longitudCola, 15, 15);

                // Restaurar el modo de mezcla normal
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                glDisable(GL_BLEND);
                glEnable(GL_LIGHTING);

            glPopMatrix(); // Fin de la cola
        glPopMatrix(); // Fin del cometa
    glPopMatrix(); // Fin de la órbita del cometa

    // Dibujar rbita de la Tierra (crculo alrededor del Sol)
    if (verOrbitas)
        dibujarOrbita(8.0f, 7.9f, 0.0f, 1.0f, 0.0f, 0.0f, 0.3f, 0.5f, 1.0f, orbitAlpha);

    // Dibujar rbita de Mercurio
    if (verOrbitas)
        dibujarOrbita(4.0f, 3.8f, 7.0f, 1.0f, 0.2f, 0.0f, 0.5f, 0.45f, 0.4f, orbitAlpha);

    // DIBUJAR MERCURIO
    glPushMatrix();
        glRotatef(7.0f, 1.0f, 0.2f, 0.0f); // Misma inclinación que su órbita
        // Posición en la elipse
        radio_a = 4.0f; radio_b = 3.8f;
        anguloRad = anguloMercurio * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);
        glRotatef(rotacionMercurio, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaMercurio);
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarEsfera(0.3, 20, 20); // Mercurio es pequeo
        glDisable(GL_TEXTURE_2D);

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f; // La primera vez está bien
            if (camaraRadio > 40.0f) alpha = 0.0f;
            else if (camaraRadio > 30.0f) alpha = 1.0f - (camaraRadio - 30.0f) / 10.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 0.5f, 0.0f, "Mercurio", alpha);
            }
        }
    glPopMatrix();

    // Dibujar rbita de Venus
    if (verOrbitas)
        dibujarOrbita(6.0f, 5.95f, 3.4f, 1.0f, -0.1f, 0.0f, 0.9f, 0.8f, 0.5f, orbitAlpha);

    // DIBUJAR VENUS
    glPushMatrix();
        glRotatef(3.4f, 1.0f, -0.1f, 0.0f); // Misma inclinación que su órbita
        radio_a = 6.0f; radio_b = 5.95f;
        anguloRad = anguloVenus * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);
        glRotatef(rotacionVenus, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaVenus);
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarEsfera(0.7, 20, 20); // Venus es similar a la Tierra
        glDisable(GL_TEXTURE_2D);

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 40.0f) alpha = 0.0f;
            else if (camaraRadio > 30.0f) alpha = 1.0f - (camaraRadio - 30.0f) / 10.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 0.8f, 0.0f, "Venus", alpha);
            }
        }
    glPopMatrix();

    // DIBUJAR LA TIERRA
    glPushMatrix();
        // Posición en la elipse
        radio_a = 8.0f; radio_b = 7.9f;
        anguloRad = anguloTierra * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);
        // Inclinación axial de la Tierra (23.5 grados)
        glRotatef(23.5f, 0.0f, 0.0f, 1.0f);
        // Rotar la Tierra sobre su propio eje
        glRotatef(rotacionTierra, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        
        // --- Primera pasada: Textura diurna (iluminada por el Sol) ---
        glEnable(GL_TEXTURE_2D);
        glColor3f(1.0f, 1.0f, 1.0f); // Restablecer a blanco para que la textura no se tiña
        glBindTexture(GL_TEXTURE_2D, texturaTierra);
        dibujarEsfera(0.8, 20, 20);   // Radio 0.8
        
        // --- Segunda pasada: Textura nocturna (luces de ciudad) ---
        // Hacemos que esta textura brille por sí misma y la mezclamos con la anterior
        // La clave es usar GL_EMISSION para que brille solo en el lado oscuro.
        // Mantenemos GL_LIGHTING habilitado, pero ajustamos las propiedades del material.
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE); // Blending aditivo para que las luces se sumen
        
        // Definir propiedades del material para la textura nocturna
        GLfloat emissionColor[] = {1.0f, 0.9f, 0.7f, 1.0f}; // Color amarillento para las luces
        GLfloat zeroColor[] = {0.0f, 0.0f, 0.0f, 1.0f}; // No reflejar luz ambiente o difusa
        
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissionColor);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, zeroColor);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, zeroColor);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zeroColor); // No especular
        
        glBindTexture(GL_TEXTURE_2D, texturaTierraNoche);
        // Las luces de la ciudad brillan con un tono amarillento
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f); // Color blanco para que la textura se aplique sin teñir
        dibujarEsfera(0.8, 20, 20); // Dibujar en la misma posición
        
        // Restaurar propiedades del material a los valores por defecto
        // Esto es crucial para que los siguientes objetos se dibujen correctamente.
        GLfloat defaultEmission[] = {0.0f, 0.0f, 0.0f, 1.0f};
        GLfloat defaultAmbient[] = {0.2f, 0.2f, 0.2f, 1.0f};
        GLfloat defaultDiffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
        GLfloat defaultSpecular[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, defaultEmission);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, defaultAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, defaultDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, defaultSpecular);
        
        // Restaurar estado de OpenGL
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);

        // --- Cuarta pasada: Atmósfera (brillo en el borde) ---
        glPushMatrix();
            // La atmósfera no rota con el planeta, siempre mira a la cámara
            glDisable(GL_LIGHTING);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE); // Blending aditivo
            glDepthMask(GL_FALSE); // No escribir en el buffer de profundidad

            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaTierraAtmosfera);

            // --- Lógica para el color de la atmósfera ---
            // Vector de la Tierra al Sol (la luz viene del origen)
            float lightVec[3] = {-x, 0.0f, -z};
            // Vector de la Tierra a la Cámara
            float viewVec[3] = {camX, camY, camZ};

            // Normalizar vectores
            float lightMag = sqrt(lightVec[0]*lightVec[0] + lightVec[2]*lightVec[2]);
            float viewMag = sqrt(viewVec[0]*viewVec[0] + viewVec[1]*viewVec[1] + viewVec[2]*viewVec[2]);
            lightVec[0] /= lightMag; lightVec[2] /= lightMag;
            viewVec[0] /= viewMag; viewVec[1] /= viewMag; viewVec[2] /= viewMag;

            // El producto escalar nos dice qué tan alineados están la vista y la luz
            // Cerca de 0: estamos en el terminador (amanecer/atardecer)
            // Cerca de -1: estamos viendo el lado diurno
            float dotProduct = lightVec[0]*viewVec[0] + lightVec[2]*viewVec[2];
            
            // Interpolar entre naranja (amanecer) y azul (día)
            float sunsetFactor = 1.0f - pow(fabs(dotProduct), 2.5f);
            float r = 0.5f + 0.5f * sunsetFactor; // De 0.5 a 1.0
            float g = 0.7f - 0.3f * sunsetFactor; // De 0.7 a 0.4
            float b = 1.0f - 0.9f * sunsetFactor; // De 1.0 a 0.1
            glColor4f(r, g, b, 0.7f);

            float atmosSize = 1.0f; // Ligeramente más grande que la Tierra (0.8)

            glBegin(GL_QUADS);
                glTexCoord2f(0,0); glVertex3f(-camRight[0]*atmosSize - camUp[0]*atmosSize, -camRight[1]*atmosSize - camUp[1]*atmosSize, -camRight[2]*atmosSize - camUp[2]*atmosSize);
                glTexCoord2f(1,0); glVertex3f( camRight[0]*atmosSize - camUp[0]*atmosSize,  camRight[1]*atmosSize - camUp[1]*atmosSize,  camRight[2]*atmosSize - camUp[2]*atmosSize);
                glTexCoord2f(1,1); glVertex3f( camRight[0]*atmosSize + camUp[0]*atmosSize,  camRight[1]*atmosSize + camUp[1]*atmosSize,  camRight[2]*atmosSize + camUp[2]*atmosSize);
                glTexCoord2f(0,1); glVertex3f(-camRight[0]*atmosSize + camUp[0]*atmosSize, -camRight[1]*atmosSize + camUp[1]*atmosSize, -camRight[2]*atmosSize + camUp[2]*atmosSize);
            glEnd();
            glPopMatrix();

        // --- Tercera pasada: Capa de nubes ---
        glPushMatrix();
            // Las nubes rotan a una velocidad ligeramente diferente a la de la Tierra
            glRotatef(rotacionNubes, 0.0f, 1.0f, 0.0f);
            
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Blending normal para transparencias
            
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaTierraNubes);
            glColor4f(1.0f, 1.0f, 1.0f, 0.9f); // Ligeramente transparentes para que se vea el océano
            
            // Dibujar una esfera ligeramente más grande para las nubes
            dibujarEsfera(0.81, 20, 20);
            glDisable(GL_BLEND);

            // Restaurar estado de OpenGL después de la atmósfera y nubes
            glDepthMask(GL_TRUE);
            glEnable(GL_LIGHTING);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // DIBUJAR LA LUNA
        glPushMatrix();
            // Órbita de la Luna alrededor de la Tierra
            glRotatef(5.1f, 1.0f, 0.0f, 0.0f); // Inclinación orbital de la Luna
            glRotatef(anguloLuna, 0.0f, 1.0f, 0.0f);
            glTranslatef(1.2f, 0.0f, 0.0f); // Distancia de la Luna a la Tierra

            // Corregir orientación de la textura
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            // Dibujar la Luna
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaLuna);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.2, 15, 15); // La Luna es más pequeña
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 40.0f) alpha = 0.0f;
            else if (camaraRadio > 30.0f) alpha = 1.0f - (camaraRadio - 30.0f) / 10.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 1.0f, 0.0f, "Tierra", alpha);
            }
        }
    glPopMatrix();

    // Dibujar rbita de Marte
    if (verOrbitas)
        dibujarOrbita(12.0f, 11.5f, 1.85f, 1.0f, 0.1f, 0.0f, 0.8f, 0.4f, 0.2f, orbitAlpha);

    // DIBUJAR MARTE
    glPushMatrix();
        glRotatef(1.85f, 1.0f, 0.1f, 0.0f); // Misma inclinación que su órbita
        radio_a = 12.0f; radio_b = 11.5f;
        anguloRad = anguloMarte * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);

        // Inclinación axial de Marte (25.2 grados)
        glRotatef(25.2f, 0.0f, 0.0f, 1.0f);
        // Rotar Marte sobre su propio eje
        glRotatef(rotacionMarte, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glEnable(GL_TEXTURE_2D);
        glColor3f(1.0f, 1.0f, 1.0f); // Restablecer a blanco para que la textura no se tiña
        glBindTexture(GL_TEXTURE_2D, texturaMarte);
        dibujarEsfera(0.5, 20, 20); // Marte es ms pequeo que la Tierra
        glDisable(GL_TEXTURE_2D);

        // DIBUJAR LUNAS DE MARTE
        // Fobos
        glPushMatrix();
            glRotatef(1.0f, 1.0f, 0.0f, 0.0f); // Inclinación orbital
            anguloRad = anguloFobos * 3.14159f / 180.0f;
            x = cos(anguloRad) * 0.6f;
            z = sin(anguloRad) * 0.6f;
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaFobos);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.02, 8, 8); // Muy pequeño
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
        // Deimos
        glPushMatrix();
            glRotatef(-2.0f, 1.0f, 0.0f, 0.0f); // Inclinación orbital
            anguloRad = anguloDeimos * 3.14159f / 180.0f;
            x = cos(anguloRad) * 0.9f;
            z = sin(anguloRad) * 0.9f;
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaDeimos);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.01, 8, 8); // Aún más pequeño
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 50.0f) alpha = 0.0f;
            else if (camaraRadio > 40.0f) alpha = 1.0f - (camaraRadio - 40.0f) / 10.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 0.7f, 0.0f, "Marte", alpha);
            }
        }
    glPopMatrix();

    // DIBUJAR CINTURÓN DE ASTEROIDES
    dibujarCinturonAsteroides();

    // DIBUJAR CINTURÓN DE KUIPER
    dibujarCinturonKuiper();

    // Dibujar rbita de Jpiter
    if (verOrbitas)
        dibujarOrbita(18.0f, 17.7f, 1.3f, 1.0f, 0.0f, 0.05f, 0.8f, 0.6f, 0.4f, orbitAlpha);
    // Plutón
    if (verOrbitas)
        dibujarOrbita(45.0f, 38.0f, 17.16f, 1.0f, 0.0f, 0.2f, 0.8f, 0.7f, 0.6f, orbitAlpha);

    // DIBUJAR JPITER
    glPushMatrix();
        glRotatef(1.3f, 1.0f, 0.0f, 0.05f); // Misma inclinación que su órbita
        radio_a = 18.0f; radio_b = 17.7f;
        anguloRad = anguloJupiter * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);

        // Rotar Jpiter sobre su propio eje
        glRotatef(rotacionJupiter, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaJupiter);
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarEsfera(1.5, 30, 30); // Jpiter es el planeta ms grande
        glDisable(GL_TEXTURE_2D);

        // DIBUJAR LUNAS DE JÚPITER
        // Ío
        glPushMatrix();
            glRotatef(2.0f, 0.0f, 0.0f, 1.0f); // Inclinación orbital
            // Órbita elíptica
            anguloRad = anguloIo * 3.14159f / 180.0f;
            x = 2.0f * cos(anguloRad); // Semieje mayor
            z = 1.9f * sin(anguloRad); // Semieje menor
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaIo);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.15f, 10, 10);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
        // Europa
        glPushMatrix();
            glRotatef(-3.0f, 0.0f, 0.0f, 1.0f); // Inclinación orbital
            // Órbita elíptica
            anguloRad = anguloEuropa * 3.14159f / 180.0f;
            x = 2.5f * cos(anguloRad); // Semieje mayor
            z = 2.45f * sin(anguloRad); // Semieje menor
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaEuropa);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.14f, 10, 10);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
        // Ganimedes
        glPushMatrix();
            glRotatef(1.5f, 1.0f, 0.0f, 0.0f); // Inclinación orbital en otro eje
            // Órbita elíptica
            anguloRad = anguloGanimedes * 3.14159f / 180.0f;
            x = 3.2f * cos(anguloRad); // Semieje mayor
            z = 3.1f * sin(anguloRad); // Semieje menor
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaGanimedes);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.2f, 10, 10);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
        // Calisto
        glPushMatrix();
            glRotatef(5.0f, 1.0f, 0.0f, 1.0f); // Inclinación orbital en un eje combinado
            // Órbita elíptica
            anguloRad = anguloCalisto * 3.14159f / 180.0f;
            x = 4.0f * cos(anguloRad); // Semieje mayor
            z = 3.9f * sin(anguloRad); // Semieje menor
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaCalisto);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.18f, 10, 10);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 60.0f) alpha = 0.0f;
            else if (camaraRadio > 45.0f) alpha = 1.0f - (camaraRadio - 45.0f) / 15.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 2.0f, 0.0f, "Jupiter", alpha);
            }
        }
    glPopMatrix();

    // Dibujar rbita de Saturno
    if (verOrbitas)
        dibujarOrbita(25.0f, 24.5f, 2.5f, 1.0f, -0.05f, 0.0f, 0.8f, 0.75f, 0.5f, orbitAlpha);

    // DIBUJAR SATURNO Y SUS ANILLOS
    glPushMatrix();
        glRotatef(2.5f, 1.0f, -0.05f, 0.0f); // Misma inclinación que su órbita
        radio_a = 25.0f; radio_b = 24.5f;
        anguloRad = anguloSaturno * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);

        // Dibujar el planeta Saturno
        glPushMatrix();
            // Inclinación axial de Saturno (26.7 grados)
            glRotatef(26.7f, 0.0f, 0.0f, 1.0f);
            glRotatef(rotacionSaturno, 0.0f, 1.0f, 0.0f);
            // Corregir orientación de la textura
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaSaturno);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(1.2, 30, 30); // Un poco ms pequeo que Jpiter
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // Dibujar los anillos
        glRotatef(-60.0f, 1.0f, 0.0f, 0.0f); // Inclinar los anillos
        glEnable(GL_BLEND); // Habilitar blending para la transparencia de la textura
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaAnillosSaturno);
        glColor4f(1.0f, 1.0f, 1.0f, 0.8f); // Color blanco, la textura hace el resto. Un poco de transparencia.
        dibujarAnillo(1.5f, 2.5f, 50);
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_BLEND); // Deshabilitar blending para el resto de objetos
        glRotatef(60.0f, 1.0f, 0.0f, 0.0f); // Deshacer inclinación de los anillos para las lunas

        // DIBUJAR LUNAS DE SATURNO
        // Titán
        glPushMatrix();
            glRotatef(0.3f, 1.0f, 0.0f, 0.0f); // Inclinación orbital
            anguloRad = anguloTitan * 3.14159f / 180.0f;
            x = 3.0f * cos(anguloRad);
            z = 2.9f * sin(anguloRad);
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaTitan);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.2f, 10, 10);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
        // Rea
        glPushMatrix();
            glRotatef(-1.0f, 0.0f, 0.0f, 1.0f); // Inclinación orbital
            anguloRad = anguloRhea * 3.14159f / 180.0f;
            x = 3.5f * cos(anguloRad);
            z = 3.4f * sin(anguloRad);
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaRhea);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.12f, 10, 10);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
        // Jápeto (órbita más lejana e inclinada)
        glPushMatrix();
            glRotatef(15.0f, 1.0f, 0.1f, 0.0f); // Inclinación orbital pronunciada
            anguloRad = anguloIapetus * 3.14159f / 180.0f;
            x = 5.0f * cos(anguloRad);
            z = 4.8f * sin(anguloRad);
            glTranslatef(x, 0.0f, z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaIapetus);
            glColor3f(1.0f, 1.0f, 1.0f);
            dibujarEsfera(0.1f, 10, 10);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 70.0f) alpha = 0.0f;
            else if (camaraRadio > 55.0f) alpha = 1.0f - (camaraRadio - 55.0f) / 15.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 2.5f, 0.0f, "Saturno", alpha);
            }
        }
    glPopMatrix();

    // Dibujar rbita de Urano
    if (verOrbitas)
        dibujarOrbita(30.0f, 29.8f, 0.77f, 1.0f, 0.0f, 0.1f, 0.6f, 0.9f, 0.9f, orbitAlpha);

    // DIBUJAR URANO
    glPushMatrix();
        glRotatef(0.77f, 1.0f, 0.0f, 0.1f); // Misma inclinación que su órbita
        radio_a = 30.0f; radio_b = 29.8f;
        anguloRad = anguloUrano * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);

        // Urano tiene una inclinacin axial extrema de ~98 grados
        glRotatef(98.0f, 1.0f, 0.0f, 0.0f);
        // Rotar Urano sobre su propio eje (inclinado)
        glRotatef(rotacionUrano, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaUrano);
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarEsfera(1.0, 25, 25);
        glDisable(GL_TEXTURE_2D);

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 80.0f) alpha = 0.0f;
            else if (camaraRadio > 65.0f) alpha = 1.0f - (camaraRadio - 65.0f) / 15.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 1.5f, 0.0f, "Urano", alpha);
            }
        }
    glPopMatrix();

    // Dibujar rbita de Neptuno
    if (verOrbitas)
        dibujarOrbita(35.0f, 34.9f, 1.77f, 1.0f, -0.1f, 0.0f, 0.4f, 0.4f, 1.0f, orbitAlpha);

    // DIBUJAR NEPTUNO
    glPushMatrix();
        glRotatef(1.77f, 1.0f, -0.1f, 0.0f); // Misma inclinación que su órbita
        radio_a = 35.0f; radio_b = 34.9f;
        anguloRad = anguloNeptuno * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);

        // Inclinación axial de Neptuno (28.3 grados)
        glRotatef(28.3f, 0.0f, 0.0f, 1.0f);
        // Rotar Neptuno sobre su propio eje
        glRotatef(rotacionNeptuno, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaNeptuno);
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarEsfera(1.0, 25, 25);
        glDisable(GL_TEXTURE_2D);

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 90.0f) alpha = 0.0f;
            else if (camaraRadio > 75.0f) alpha = 1.0f - (camaraRadio - 75.0f) / 15.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 1.5f, 0.0f, "Neptuno", alpha);
            }
        }
    glPopMatrix();

    // DIBUJAR PLUTÓN
    glPushMatrix();
        glRotatef(17.16f, 1.0f, 0.0f, 0.2f); // Misma inclinación que su órbita
        radio_a = 45.0f; radio_b = 38.0f;
        anguloRad = anguloPluton * 3.14159f / 180.0f;
        x = cos(anguloRad) * radio_a;
        z = sin(anguloRad) * radio_b;
        glTranslatef(x, 0.0f, z);

        // Rotar Plutón sobre su propio eje
        glRotatef(rotacionPluton, 0.0f, 1.0f, 0.0f);
        // Corregir orientación de la textura
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaPluton);
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarEsfera(0.25, 20, 20); // Plutón es muy pequeño
        glDisable(GL_TEXTURE_2D);

        // Órbita de Caronte alrededor de Plutón
        // DIBUJAR CARONTE
        glPushMatrix();
            // Órbita de Caronte alrededor de Plutón
            glRotatef(anguloCaronte, 0.0f, 1.0f, 0.3f); // Órbita ligeramente inclinada respecto a Plutón
            glTranslatef(0.8f, 0.0f, 0.0f); // Distancia a Plutón

            // Corregir orientación de la textura
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glEnable(GL_TEXTURE_2D);
        glColor3f(1.0f, 1.0f, 1.0f); // Restablecer a blanco para que la textura no se tiña
            glBindTexture(GL_TEXTURE_2D, texturaCaronte);
            dibujarEsfera(0.12f, 15, 15); // Caronte es aprox. la mitad de Plutón
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // Dibujar etiqueta con desvanecimiento
        if (verNombres) {
            float alpha = 1.0f;
            if (camaraRadio > 100.0f) alpha = 0.0f;
            else if (camaraRadio > 85.0f) alpha = 1.0f - (camaraRadio - 85.0f) / 15.0f;
            if (alpha > 0.0f) {
                dibujarTexto3D(0.0f, 0.5f, 0.0f, "Pluton", alpha);
            }
        }
    glPopMatrix();

    // DIBUJAR SONDA VOYAGER 1
    dibujarSonda(&voyager1);

    // Dibujar el HUD al final, sobre todo lo demás
    dibujarHUD();

    glutSwapBuffers();
}

void actualizar(int valor) {
    if (!pausado) {
        // --- Actualización de ángulos de traslación con velocidad variable (Leyes de Kepler) ---
        // La velocidad angular es inversamente proporcional al cuadrado de la distancia.
        // d(theta)/dt ~ 1/r^2.  Calculamos r para cada planeta en su elipse.

        // Actualizar el pulso del Sol
        pulsoSol = sin(glutGet(GLUT_ELAPSED_TIME) / 1000.0f * 1.5f); // 1.5f es la velocidad del pulso

        // Actualizar el brillo de las estrellas
        // Combino dos senos con frecuencias diferentes para un parpadeo más aleatorio
        float tiempo = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
        brilloEstrellas = 0.9f + (sin(tiempo * 0.5f) + sin(tiempo * 2.3f)) * 0.05f; // Varia sutilmente entre 0.8 y 1.0

        const float KEPLER_CONST = 50.0f; // Constante para ajustar la velocidad general
        float r;

        r = sqrt(pow(4.0f * cos(anguloMercurio * 3.14159f/180.0f), 2) + pow(3.8f * sin(anguloMercurio * 3.14159f/180.0f), 2));
        anguloMercurio += (KEPLER_CONST / (r*r)) * velocidad;
        r = sqrt(pow(6.0f * cos(anguloVenus * 3.14159f/180.0f), 2) + pow(5.95f * sin(anguloVenus * 3.14159f/180.0f), 2));
        anguloVenus += (KEPLER_CONST / (r*r)) * velocidad;
        r = sqrt(pow(8.0f * cos(anguloTierra * 3.14159f/180.0f), 2) + pow(7.9f * sin(anguloTierra * 3.14159f/180.0f), 2));
        anguloTierra += (KEPLER_CONST / (r*r)) * velocidad;
        r = sqrt(pow(12.0f * cos(anguloMarte * 3.14159f/180.0f), 2) + pow(11.5f * sin(anguloMarte * 3.14159f/180.0f), 2));
        anguloMarte += (KEPLER_CONST / (r*r)) * velocidad;
        r = sqrt(pow(18.0f * cos(anguloJupiter * 3.14159f/180.0f), 2) + pow(17.7f * sin(anguloJupiter * 3.14159f/180.0f), 2));
        anguloJupiter += (KEPLER_CONST / (r*r)) * velocidad;
        r = sqrt(pow(25.0f * cos(anguloSaturno * 3.14159f/180.0f), 2) + pow(24.5f * sin(anguloSaturno * 3.14159f/180.0f), 2));
        anguloSaturno += (KEPLER_CONST / (r*r)) * velocidad;
        r = sqrt(pow(30.0f * cos(anguloUrano * 3.14159f/180.0f), 2) + pow(29.8f * sin(anguloUrano * 3.14159f/180.0f), 2));
        anguloUrano += (KEPLER_CONST / (r*r)) * velocidad;
        r = sqrt(pow(35.0f * cos(anguloNeptuno * 3.14159f/180.0f), 2) + pow(34.9f * sin(anguloNeptuno * 3.14159f/180.0f), 2));
        anguloNeptuno += (KEPLER_CONST / (r*r)) * velocidad;

        // Actualizar Plutón
        r = sqrt(pow(45.0f * cos(anguloPluton * 3.14159f/180.0f), 2) + pow(38.0f * sin(anguloPluton * 3.14159f/180.0f), 2));
        anguloPluton += (KEPLER_CONST / (r*r)) * velocidad;

        // Actualizar cometa
        float r_cometa = sqrt(pow(miCometa.radio_a * cos(miCometa.angulo * 3.14159f/180.0f), 2) + pow(miCometa.radio_b * sin(miCometa.angulo * 3.14159f/180.0f), 2));
        miCometa.angulo += (KEPLER_CONST * 2.0f / (r_cometa*r_cometa)) * velocidad; // Se mueve más rápido
        if (miCometa.angulo > 360.0f) miCometa.angulo -= 360.0f;
        // Pre-calcular la posición del cometa para usarla en display()
        float anguloRadCometa = miCometa.angulo * 3.14159f / 180.0f;
        miCometa.x = cos(anguloRadCometa) * miCometa.radio_a;
        miCometa.z = sin(anguloRadCometa) * miCometa.radio_b;

        // Actualizar lunas
        anguloIo += 2.0f * velocidad;
        anguloEuropa += 1.0f * velocidad;
        anguloGanimedes += 0.5f * velocidad;
        anguloCalisto += 0.25f * velocidad;
        anguloLuna += 0.5f * velocidad; // La Luna orbita la Tierra
        anguloTitan += 0.35f * velocidad;
        anguloRhea += 0.8f * velocidad;
        anguloIapetus += 0.1f * velocidad;
        anguloCaronte += 2.0f * velocidad;
        anguloFobos += 5.0f * velocidad; // Orbita muy rápido
        anguloDeimos += 1.5f * velocidad;

        // Actualizar ngulos de rotacin
        rotacionTierra += 2.0f * velocidad;  // La Tierra rota sobre su eje
        rotacionNubes += 2.2f * velocidad;   // Las nubes se mueven un poco más rápido
        rotacionMarte += 1.9f * velocidad; // La rotacin de Marte es similar a la de la Tierra
        rotacionMercurio += 0.2f * velocidad; // Mercurio rota muy lento
        rotacionVenus += 0.1f * velocidad; // Venus rota lentsimo y retrgrado
        rotacionJupiter += 4.0f * velocidad; // Jpiter rota muy rpido
        rotacionSaturno += 4.2f * velocidad; // Saturno tambin rota rpido
        rotacionUrano += 2.5f * velocidad;   // Urano rota rpido
        rotacionNeptuno += 2.8f * velocidad; // Neptuno rota rpido
        rotacionPluton += 0.3f * velocidad;  // Plutón rota lentamente
        rotacionSol += 0.1f * velocidad;     // El Sol rota muy lentamente

        // Mantener los ngulos en el rango 0-360
        if (anguloTierra > 360.0f) anguloTierra -= 360.0f;
        if (rotacionNubes > 360.0f) rotacionNubes -= 360.0f;
        if (rotacionTierra > 360.0f) rotacionTierra -= 360.0f;
        if (anguloMarte > 360.0f) anguloMarte -= 360.0f;
        if (rotacionMarte > 360.0f) rotacionMarte -= 360.0f;
        if (anguloMercurio > 360.0f) anguloMercurio -= 360.0f;
        if (rotacionMercurio > 360.0f) rotacionMercurio -= 360.0f;
        if (anguloVenus > 360.0f) anguloVenus -= 360.0f;
        if (rotacionVenus > 360.0f) rotacionVenus -= 360.0f;
        if (anguloJupiter > 360.0f) anguloJupiter -= 360.0f;
        if (rotacionJupiter > 360.0f) rotacionJupiter -= 360.0f;
        if (anguloSaturno > 360.0f) anguloSaturno -= 360.0f;
        if (rotacionSaturno > 360.0f) rotacionSaturno -= 360.0f;
        if (anguloUrano > 360.0f) anguloUrano -= 360.0f;
        if (rotacionUrano > 360.0f) rotacionUrano -= 360.0f;
        if (anguloNeptuno > 360.0f) anguloNeptuno -= 360.0f;
        if (rotacionNeptuno > 360.0f) rotacionNeptuno -= 360.0f;
        if (anguloPluton > 360.0f) anguloPluton -= 360.0f;
        if (rotacionPluton > 360.0f) rotacionPluton -= 360.0f;
        if (rotacionSol > 360.0f) rotacionSol -= 360.0f;
        if (anguloCaronte > 360.0f) anguloCaronte -= 360.0f;

        if (anguloIo > 360.0f) anguloIo -= 360.0f;
        if (anguloEuropa > 360.0f) anguloEuropa -= 360.0f;
        if (anguloGanimedes > 360.0f) anguloGanimedes -= 360.0f;
        if (anguloCalisto > 360.0f) anguloCalisto -= 360.0f;
        if (anguloLuna > 360.0f) anguloLuna -= 360.0f;
        if (anguloTitan > 360.0f) anguloTitan -= 360.0f;
        if (anguloRhea > 360.0f) anguloRhea -= 360.0f;
        if (anguloIapetus > 360.0f) anguloIapetus -= 360.0f;

        if (anguloFobos > 360.0f) anguloFobos -= 360.0f;
        if (anguloDeimos > 360.0f) anguloDeimos -= 360.0f;
        // Actualizar asteroides
        for (int i = 0; i < NUM_ASTEROIDES; i++) {
            cinturonAsteroides[i].angulo += cinturonAsteroides[i].velocidad * velocidad;
            if (cinturonAsteroides[i].angulo > 360.0f) cinturonAsteroides[i].angulo -= 360.0f;

            cinturonAsteroides[i].rotacionAngulo += cinturonAsteroides[i].rotacionVelocidad * velocidad;
            if (cinturonAsteroides[i].rotacionAngulo > 360.0f) cinturonAsteroides[i].rotacionAngulo -= 360.0f;
        }

        // Actualizar cinturón de Kuiper
        for (int i = 0; i < NUM_ASTEROIDES_KUIPER; i++) {
            cinturonKuiper[i].angulo += cinturonKuiper[i].velocidad * velocidad;
            if (cinturonKuiper[i].angulo > 360.0f) cinturonKuiper[i].angulo -= 360.0f;

            cinturonKuiper[i].rotacionAngulo += cinturonKuiper[i].rotacionVelocidad * velocidad;
            if (cinturonKuiper[i].rotacionAngulo > 360.0f) cinturonKuiper[i].rotacionAngulo -= 360.0f;
        }

        // Actualizar Voyager 1
        {
            // Simular la gravedad del Sol
            const float G_SOLAR = 0.01f; // Constante de gravedad ajustada para la simulación
            float distSq = voyager1.posX * voyager1.posX + voyager1.posY * voyager1.posY + voyager1.posZ * voyager1.posZ;
            float dist = sqrt(distSq);

            if (dist > 0.1f) { // Evitar división por cero
                // Aceleración = G / r^2 en la dirección opuesta a la posición
                float accel = G_SOLAR / distSq;
                voyager1.velX -= (voyager1.posX / dist) * accel * velocidad;
                voyager1.velY -= (voyager1.posY / dist) * accel * velocidad;
                voyager1.velZ -= (voyager1.posZ / dist) * accel * velocidad;
            }

            // Actualizar posición
            voyager1.posX += voyager1.velX * velocidad * 0.1f;
            voyager1.posY += voyager1.velY * velocidad * 0.1f;
            voyager1.posZ += voyager1.velZ * velocidad * 0.1f;

            // Orientar la antena hacia el Sol (origen)
            voyager1.rotAngle = atan2(voyager1.posX, voyager1.posZ) * 180.0f / 3.14159f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, actualizar, 0);  // ~60 FPS
}

void limpiarAlSalir(void) {
    guardarEstadoCamara("camera_state.dat"); // Guardado automático al salir
    gluDeleteQuadric(quad); // Liberar la memoria del objeto quadric
}

void guardarEstadoCamara(const char* nombreArchivo) {
    char rutaCompleta[128];
    sprintf(rutaCompleta, "saves/%s", nombreArchivo);
    FILE* fp = fopen(rutaCompleta, "w");
    if (fp == NULL) {
        printf("Error: No se pudo guardar el estado de la camara en '%s'.\n", rutaCompleta);
        return;
    }
    fprintf(fp, "%d\n", camaraTarget);
    fprintf(fp, "%f\n", camaraRadio);
    fprintf(fp, "%f\n", camaraTheta);
    fprintf(fp, "%f\n", camaraPhi);
    fprintf(fp, "%d\n", verOrbitas);
    fprintf(fp, "%d\n", verNombres);
    fprintf(fp, "%f\n", velocidad);
    fclose(fp);
    printf("Estado de la camara guardado en '%s'.\n", rutaCompleta);
}

void cargarEstadoCamara(const char* nombreArchivo) {
    char rutaCompleta[128];
    sprintf(rutaCompleta, "saves/%s", nombreArchivo);
    FILE* fp = fopen(rutaCompleta, "r");
    if (fp == NULL) {
        printf("No se encontro archivo de estado '%s', usando valores por defecto.\n", rutaCompleta);
        return;
    }
    fscanf(fp, "%d", &camaraTarget);
    fscanf(fp, "%f", &camaraRadio);
    fscanf(fp, "%f", &camaraTheta);
    fscanf(fp, "%f", &camaraPhi);
    fscanf(fp, "%d", &verOrbitas);
    fscanf(fp, "%d", &verNombres);
    fscanf(fp, "%f", &velocidad);
    fclose(fp);
    printf("Estado de la camara cargado desde '%s'.\n", rutaCompleta);
}

void guardarEstadoCamaraComo(void) {
    char nombreArchivo[100];
    printf("\n--- GUARDAR ESTADO ---\n");
    printf("Introduce el nombre del archivo (ej: mi_vista.dat): ");
    // Pausar la simulación para poder escribir en la consola
    pausado = 1;
    scanf("%99s", nombreArchivo);
    guardarEstadoCamara(nombreArchivo);
    pausado = 0; // Reanudar la simulación
}

void cargarEstadoCamaraDesde(void) {
    char nombreArchivo[100];
    printf("\n--- CARGAR ESTADO ---\n");
    printf("Introduce el nombre del archivo a cargar: ");
    // Pausar la simulación para poder escribir en la consola
    pausado = 1;
    scanf("%99s", nombreArchivo);
    cargarEstadoCamara(nombreArchivo);
    pausado = 0; // Reanudar la simulación
}
