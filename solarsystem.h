#ifndef SOLAR_SYSTEM_H
#define SOLAR_SYSTEM_H

#include <GL/freeglut.h>

// Definir GL_CLAMP_TO_EDGE si no está definido
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

// --- Variables Globales (declaradas como extern) ---

// Ángulos de rotación y traslación
extern float anguloTierra;
extern float anguloEstela;
extern float rotacionNubes;
extern float rotacionTierra;
extern float anguloLuna;
extern float anguloMarte;
extern float anguloFobos;
extern float anguloDeimos;
extern float rotacionMarte;
extern float anguloMercurio;
extern float rotacionMercurio;
extern float anguloVenus;
extern float rotacionVenus;
extern float anguloJupiter;
extern float rotacionJupiter;
extern float anguloSaturno;
extern float rotacionSaturno;
extern float anguloUrano;
extern float rotacionUrano;
extern float anguloNeptuno;
extern float rotacionNeptuno;
extern float anguloPluton;
extern float rotacionPluton;
extern float anguloCaronte;
extern float rotacionCaronte;

// Sol
extern float rotacionSol;
extern float pulsoSol;
extern float brilloEstrellas;

// Lunas de los gigantes gaseosos
extern float anguloIo, anguloEuropa, anguloGanimedes, anguloCalisto;
extern float anguloTitan, anguloRhea, anguloIapetus;

// Cámara orbital
extern float camaraRadio;
extern float camaraTheta;
extern float camaraPhi;
extern const float CAMARA_VELOCIDAD;

extern int camaraTarget;

// HUD
extern int windowWidth;
extern int windowHeight;
extern const char* nombresPlanetas[];
// Datos de los planetas para el HUD
extern const float diametros[];
extern const char* datosCuriosos[];


// Control de velocidad
extern float velocidad;
extern int pausado;

// Control de visibilidad
extern int verOrbitas;
extern int verNombres;

// Texturas
extern GLuint skybox_ft, skybox_bk, skybox_lf, skybox_rt, skybox_up, skybox_dn;
extern GLuint texturaSol, texturaMercurio, texturaVenus, texturaTierra, texturaMarte,
       texturaJupiter, texturaSaturno, texturaUrano, texturaNeptuno, texturaAnillosSaturno, texturaSolGlow, texturaCometa, texturaPluton, texturaCaronte, texturaAsteroide1, texturaAsteroide2, texturaAsteroide3, texturaVoyager, texturaTierraNoche, texturaTierraNubes, texturaTierraAtmosfera, texturaFobos, texturaDeimos,
       texturaIo, texturaEuropa, texturaGanimedes, texturaCalisto, texturaTitan, texturaLuna, texturaRhea, texturaIapetus;

// Display Lists para optimización
extern GLuint dlAsteroide1, dlAsteroide2, dlAsteroide3;

// Objeto Quadric para dibujar esferas
extern GLUquadric* quad;

// Cinturón de asteroides
#define NUM_ASTEROIDES 5000
typedef struct {
    float radioOrbita;
    float angulo;
    float velocidad;
    float tamano;
    float altura;
    float rotacionAngulo;
    float rotacionVelocidad;
    float rotacionEjeX;
    float rotacionEjeY;
    float rotacionEjeZ;
    float colorR, colorG, colorB;
    int texturaIndex;
} Asteroide;

extern Asteroide cinturonAsteroides[NUM_ASTEROIDES];

// Cinturón de Kuiper
#define NUM_ASTEROIDES_KUIPER 3000
extern Asteroide cinturonKuiper[NUM_ASTEROIDES_KUIPER];

// Nube de Oort
#define NUM_OORT_POINTS 10000
typedef struct {
    float x, y, z;
    float brillo;
} OortPoint;
extern OortPoint nubeOort[NUM_OORT_POINTS];

// --- Estructura para la sonda Voyager ---
typedef struct {
    float posX, posY, posZ;
    float velX, velY, velZ;
    float rotAngle;
    float rotAxisX, rotAxisY, rotAxisZ;
    float rotSpeed;
} Sonda;

extern Sonda voyager1;

// --- Estructura y variable para el Cometa ---
typedef struct {
    float angulo;
    float tamano;
    // Parámetros orbitales
    float radio_a; // Semieje mayor
    float radio_b; // Semieje menor
    float inclinacion;
    float rotacionOrbitaY; // Rotación de la elipse sobre el eje Y
    // Posición calculada
    float x, y, z;
} Cometa;

extern Cometa miCometa;

// --- Prototipos de Funciones ---

// De init.c
void inicializar();
void crearMenu();
GLuint cargarTextura(const char* nombreArchivo);

// De drawing.c
void dibujarEsfera(float radio, int meridianos, int paralelos);
void dibujarSkybox(float targetX, float targetY, float targetZ);
void dibujarAnillo(float radioInterior, float radioExterior, int segmentos);
void dibujarColaCometaCurva(float longitud, float base, float curvatura);
void dibujarOrbita(float radio_a, float radio_b, float inclinacion, float rotX, float rotY, float rotZ, float r, float g, float b, float alpha);
void dibujarCinturonKuiper();
void dibujarCinturonAsteroides();
void dibujarHUD();
void dibujarSonda(Sonda* sonda);
void dibujarNubeOort();
void dibujarTexto3D(float x, float y, float z, const char* texto, float alpha);

// De callbacks.c
void reshape(int ancho, int alto);
void teclado(unsigned char tecla, int x, int y);
void teclasEspeciales(int tecla, int x, int y);
void menuHandler(int opcion);

// De solarsystem.c
void display();
void actualizar(int valor);
void guardarEstadoCamara(const char* nombreArchivo);
void guardarEstadoCamaraComo(void);
void limpiarAlSalir(void);
void cargarEstadoCamara(const char* nombreArchivo);
void cargarEstadoCamaraDesde(void);

#endif // SOLAR_SYSTEM_H