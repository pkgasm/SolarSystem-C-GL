#include <stdio.h>
#include <stdlib.h> // Para rand() y srand()

#include "solarsystem.h"

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Sistema Solar Simple - FreeGLUT");

    inicializar();
    crearMenu();

    // Registrar la función de limpieza para que se ejecute al cerrar la ventana
    glutCloseFunc(limpiarAlSalir);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclasEspeciales); // Registrar la nueva función de callback
    glutTimerFunc(16, actualizar, 0);

    printf("=== CONTROLES ===\n");
    printf("ESPACIO: Pausar/Reanudar\n");
    printf("+/-: Aumentar/Disminuir velocidad\n");
    printf("R: Resetear animacion\n");
    printf("Menú (clic derecho): Seguir objetos, Opciones de visualizacion\n");
    printf("Flechas: Orbitar la cmara\n");
    printf("Re Pg/Av Pg: Acercar/Alejar\n");
    printf("ESC: Salir\n");

    glutMainLoop();
    return 0;
}
