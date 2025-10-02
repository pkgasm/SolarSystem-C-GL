#include "solarsystem.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <stdio.h>
#include <stdlib.h> // Para rand() y srand()
#include <time.h>   // Para time()
#include <math.h>

GLuint cargarTextura(const char* nombreArchivo) {
    GLuint idTextura;
    glGenTextures(1, &idTextura);
    glBindTexture(GL_TEXTURE_2D, idTextura);

    // Configurar parmetros de la textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int ancho, alto, canales;
    unsigned char* data = stbi_load(nombreArchivo, &ancho, &alto, &canales, 0);
    if (data) {
        GLenum formato = (canales == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, formato, ancho, alto, 0, formato, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    } else {
        printf("Error al cargar la textura: %s\n", nombreArchivo);
    }
    return idTextura;
}

void crearDisplayListsAsteroides() {
    // Crear una display list para cada tipo de asteroide
    dlAsteroide1 = glGenLists(1);
    glNewList(dlAsteroide1, GL_COMPILE);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaAsteroide1);
        dibujarEsfera(1.0, 8, 8); // Esfera unitaria
        glDisable(GL_TEXTURE_2D);
    glEndList();

    dlAsteroide2 = glGenLists(1);
    glNewList(dlAsteroide2, GL_COMPILE);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaAsteroide2);
        dibujarEsfera(1.0, 8, 8);
        glDisable(GL_TEXTURE_2D);
    glEndList();

    dlAsteroide3 = glGenLists(1);
    glNewList(dlAsteroide3, GL_COMPILE);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaAsteroide3);
        dibujarEsfera(1.0, 8, 8);
        glDisable(GL_TEXTURE_2D);
    glEndList();
}

void inicializar() {
    // Cargar el estado de la cámara guardado automáticamente, si existe
    cargarEstadoCamara("camera_state.dat");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);  // Fondo negro
    glEnable(GL_DEPTH_TEST);                 // Habilitar prueba de profundidad
    glEnable(GL_LIGHTING);                   // Habilitar iluminacin
    glEnable(GL_LIGHT0);                     // Habilitar luz 0
    glEnable(GL_COLOR_MATERIAL);             // Permitir colores con iluminacin
    glEnable(GL_BLEND);                      // Habilitar transparencias para la estela
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Crear y configurar el objeto quadric para las esferas
    quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricOrientation(quad, GLU_OUTSIDE); // Asegura que las texturas se vean desde fuera

    // Configurar la luz (viene del Sol)
    GLfloat luzAmbiente[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat luzDifusa[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, luzAmbiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);

    srand(time(NULL));

    // Cargar las texturas del skybox
    skybox_ft = cargarTextura("textures/milkyway_ft.jpg");
    skybox_bk = cargarTextura("textures/milkyway_bk.jpg");
    skybox_lf = cargarTextura("textures/milkyway_lf.jpg");
    skybox_rt = cargarTextura("textures/milkyway_rt.jpg");
    skybox_up = cargarTextura("textures/milkyway_up.jpg");
    skybox_dn = cargarTextura("textures/milkyway_dn.jpg");

    // Cargar texturas de los planetas
    texturaSol = cargarTextura("textures/sun.jpg");
    texturaSolGlow = cargarTextura("textures/glow.png");
    texturaMercurio = cargarTextura("textures/mercury.jpg");
    texturaVenus = cargarTextura("textures/venus.jpg");
    texturaTierra = cargarTextura("textures/earth.jpg");
    texturaMarte = cargarTextura("textures/mars.jpg");
    texturaJupiter = cargarTextura("textures/jupiter.jpg");
    texturaSaturno = cargarTextura("textures/saturn.jpg");
    texturaUrano = cargarTextura("textures/uranus.jpg");
    texturaNeptuno = cargarTextura("textures/neptune.jpg");
    texturaAnillosSaturno = cargarTextura("textures/saturn_ring.png");
    texturaIo = cargarTextura("textures/io.jpg");
    texturaEuropa = cargarTextura("textures/europa.jpg");
    texturaGanimedes = cargarTextura("textures/ganymede.jpg");
    texturaCalisto = cargarTextura("textures/callisto.jpg");
    texturaTitan = cargarTextura("textures/titan.jpg");
    texturaRhea = cargarTextura("textures/rhea.jpg");
    texturaIapetus = cargarTextura("textures/iapetus.jpg");
    texturaCometa = cargarTextura("textures/moon.jpg"); // Reutilizar la textura de la luna para el cometa
    texturaPluton = cargarTextura("textures/pluto.jpg");
    texturaCaronte = cargarTextura("textures/charon.jpg");
    texturaLuna = cargarTextura("textures/moon.jpg");
    texturaVoyager = cargarTextura("textures/voyager.jpg"); // Reutilizar una textura dorada o metálica
    texturaTierraNoche = cargarTextura("textures/earth_night.jpg");
    texturaTierraNubes = cargarTextura("textures/earth_clouds.png");
    texturaFobos = cargarTextura("textures/asteroid1.jpg"); // Reutilizar textura de asteroide
    texturaDeimos = cargarTextura("textures/asteroid2.jpg"); // Reutilizar textura de asteroide
    texturaTierraAtmosfera = cargarTextura("textures/atmosphere.png");

    // Cargar texturas de asteroides
    texturaAsteroide1 = cargarTextura("textures/asteroid1.jpg");
    texturaAsteroide2 = cargarTextura("textures/asteroid2.jpg");
    texturaAsteroide3 = cargarTextura("textures/asteroid3.jpg");

    // Crear las display lists después de cargar las texturas
    crearDisplayListsAsteroides();

    // Generar el cinturón de asteroides
    for (int i = 0; i < NUM_ASTEROIDES; i++) {
        // Generar asteroides en un toroide (forma de donut) entre Marte y Júpiter
        float radioToroide = 15.0f; // Radio principal del toroide (centro del cinturón)
        float grosorToroide = 2.5f;  // Radio del "tubo" del toroide

        // Ángulo para la sección transversal del toroide
        float phi = (rand() % 360) * 3.14159f / 180.0f;
        float distanciaSeccion = ((rand() % (int)(grosorToroide * 100)) / 100.0f);

        // Posición orbital y altura
        cinturonAsteroides[i].radioOrbita = radioToroide + cos(phi) * distanciaSeccion;
        cinturonAsteroides[i].altura = sin(phi) * distanciaSeccion; // Posición Y relativa al plano

        cinturonAsteroides[i].angulo = (float)(rand() % 360);
        cinturonAsteroides[i].velocidad = 0.1f + ((rand() % 20) / 100.0f);
        cinturonAsteroides[i].tamano = 0.02f + ((rand() % 30) / 1000.0f);

        // Añadir más irregularidad a la altura
        cinturonAsteroides[i].altura += ((rand() % 100) - 50) / 100.0f;

        // Asignar color y forma aleatorios
        cinturonAsteroides[i].colorR = 0.5f + ((rand() % 10) / 100.0f); // Tonos de marrón
        cinturonAsteroides[i].colorG = 0.4f + ((rand() % 10) / 100.0f);
        cinturonAsteroides[i].colorB = 0.3f + ((rand() % 10) / 100.0f);
        cinturonAsteroides[i].texturaIndex = rand() % 3; // Asignar una de las 3 texturas

        // Inicializar propiedades de rotación
        cinturonAsteroides[i].rotacionAngulo = (float)(rand() % 360);
        cinturonAsteroides[i].rotacionVelocidad = ((rand() % 100) / 50.0f) - 1.0f; // Velocidad entre -1.0 y 1.0

        // Generar un eje de rotación aleatorio y normalizarlo
        float ejeX = ((rand() % 200) - 100) / 100.0f;
        float ejeY = ((rand() % 200) - 100) / 100.0f;
        float ejeZ = ((rand() % 200) - 100) / 100.0f;
        float magnitud = sqrt(ejeX*ejeX + ejeY*ejeY + ejeZ*ejeZ);
        cinturonAsteroides[i].rotacionEjeX = ejeX / magnitud;
        cinturonAsteroides[i].rotacionEjeY = ejeY / magnitud;
        cinturonAsteroides[i].rotacionEjeZ = ejeZ / magnitud;
    }

    // Generar el cinturón de Kuiper
    for (int i = 0; i < NUM_ASTEROIDES_KUIPER; i++) {
        // Generar objetos en un toroide más allá de Neptuno
        float radioToroide = 50.0f; // Radio principal del toroide (centro del cinturón)
        float grosorToroide = 15.0f;  // Es un cinturón muy ancho

        // Ángulo para la sección transversal del toroide
        float phi = (rand() % 360) * 3.14159f / 180.0f;
        float distanciaSeccion = ((rand() % (int)(grosorToroide * 100)) / 100.0f);

        // Posición orbital y altura
        cinturonKuiper[i].radioOrbita = radioToroide + cos(phi) * distanciaSeccion;
        cinturonKuiper[i].altura = sin(phi) * distanciaSeccion * 0.5f; // Menos alto que ancho

        cinturonKuiper[i].angulo = (float)(rand() % 360);
        cinturonKuiper[i].velocidad = 0.02f + ((rand() % 10) / 1000.0f); // Mucho más lentos
        cinturonKuiper[i].tamano = 0.03f + ((rand() % 40) / 1000.0f);

        // Asignar color y forma aleatorios (tonos más fríos/helados)
        cinturonKuiper[i].colorR = 0.6f + ((rand() % 20) / 100.0f);
        cinturonKuiper[i].colorG = 0.7f + ((rand() % 20) / 100.0f);
        cinturonKuiper[i].colorB = 0.8f + ((rand() % 20) / 100.0f);
        cinturonKuiper[i].texturaIndex = rand() % 3; // Asignar una de las 3 texturas

        // Inicializar propiedades de rotación
        cinturonKuiper[i].rotacionAngulo = (float)(rand() % 360);
        cinturonKuiper[i].rotacionVelocidad = ((rand() % 50) / 50.0f) - 0.5f;
        cinturonKuiper[i].rotacionEjeX = ((rand() % 200) - 100) / 100.0f;
        cinturonKuiper[i].rotacionEjeY = ((rand() % 200) - 100) / 100.0f;
        cinturonKuiper[i].rotacionEjeZ = ((rand() % 200) - 100) / 100.0f;
    }

    // Generar la Nube de Oort
    float radioOort = 150.0f; // Un radio muy grande
    for (int i = 0; i < NUM_OORT_POINTS; i++) {
        // Usar coordenadas esféricas para distribuir puntos uniformemente en una esfera
        float u = (float)rand() / RAND_MAX; // 0 a 1
        float v = (float)rand() / RAND_MAX; // 0 a 1

        float theta = 2.0f * 3.14159f * u; // Ángulo azimutal (0 a 2*PI)
        float phi = acos(2.0f * v - 1.0f); // Ángulo polar (0 a PI)

        nubeOort[i].x = radioOort * sin(phi) * cos(theta);
        nubeOort[i].y = radioOort * sin(phi) * sin(theta);
        nubeOort[i].z = radioOort * cos(phi);

        // Dar a cada punto un brillo ligeramente diferente para que parpadeen sutilmente
        nubeOort[i].brillo = 0.4f + ((rand() % 40) / 100.0f);
    }

    // Inicializar la sonda Voyager 1
    // Posición inicial justo después del encuentro con Saturno
    voyager1.posX = 26.0f;
    voyager1.posY = 5.0f;
    voyager1.posZ = 10.0f;
    // Velocidad inicial alta, escapando del sistema solar
    voyager1.velX = 0.08f;
    voyager1.velY = 0.02f;
    voyager1.velZ = 0.05f;
    voyager1.rotAngle = 0.0f;
    voyager1.rotSpeed = 0.0f; // La rotación será controlada para apuntar al Sol

    // Inicializar el cometa
    miCometa.angulo = 0.0f;
    miCometa.tamano = 0.15f;
    miCometa.radio_a = 40.0f; // Semieje mayor (muy largo)
    miCometa.radio_b = 8.0f;  // Semieje menor (crea alta excentricidad)
    miCometa.inclinacion = 25.0f; // Órbita inclinada 25 grados
    miCometa.rotacionOrbitaY = 45.0f; // Rota la elipse para que no esté alineada con los ejes
    miCometa.x = miCometa.radio_a; // Posición inicial
    miCometa.y = 0.0f;
    miCometa.z = 0.0f;
}

void crearMenu() {
    int menuTierra, menuMarte, menuJupiter, menuSaturno, menuPluton, menuVer, menuArchivo;

    // Submenú para la Tierra
    menuTierra = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Luna", 9);

    // Submenú para Júpiter
    menuJupiter = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Io", 10);
    glutAddMenuEntry("Europa", 11);
    glutAddMenuEntry("Ganimedes", 12);
    glutAddMenuEntry("Calisto", 13);

    // Submenú para Saturno
    menuSaturno = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Titan", 14);
    glutAddMenuEntry("Rea", 15);
    glutAddMenuEntry("Japeto", 16);

    // Submenú para Plutón
    menuPluton = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Caronte", 19);

    // Submenú para Ver
    menuVer = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Ver/Ocultar Orbitas", 100);
    glutAddMenuEntry("Ver/Ocultar Nombres", 101);

    // Submenú para Archivo
    menuArchivo = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Guardar estado como...", 102);
    glutAddMenuEntry("Cargar estado desde...", 103);

    // Submenú para Marte
    menuMarte = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Fobos", 21);
    glutAddMenuEntry("Deimos", 22);


    // Menú principal
    glutCreateMenu(menuHandler);
    glutAddMenuEntry("Sol", 0);
    glutAddMenuEntry("Mercurio", 1);
    glutAddMenuEntry("Venus", 2);
    glutAddSubMenu("Tierra", menuTierra);
    glutAddSubMenu("Marte", menuMarte);
    glutAddSubMenu("Jupiter", menuJupiter);
    glutAddSubMenu("Saturno", menuSaturno);
    glutAddMenuEntry("Urano", 7);
    glutAddMenuEntry("Neptuno", 8);
    glutAddSubMenu("Pluton", menuPluton);
    glutAddSubMenu("Archivo", menuArchivo);
    glutAddSubMenu("Ver", menuVer);
    glutAddMenuEntry("Cometa", 17);
    glutAddMenuEntry("Voyager 1", 20);

    glutAttachMenu(GLUT_RIGHT_BUTTON);
}