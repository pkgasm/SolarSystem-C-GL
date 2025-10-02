# Sistema Solar 3D en C y OpenGL

Una simulación interactiva del sistema solar construida con C y la librería FreeGLUT. Este proyecto renderiza los planetas, sus lunas principales, cinturones de asteroides y otros cuerpos celestes con órbitas y rotaciones realistas.

![Screenshot del Sistema Solar](screenshot.png)

## Características

*   **Sistema Solar Detallado**: Incluye el Sol, 8 planetas, lunas principales (Luna, lunas galileanas, Fobos, Deimos, etc.), Plutón y Caronte.
*   **Cuerpos Menores**: Simulación de un denso Cinturón de Asteroides, el Cinturón de Kuiper y la lejana Nube de Oort.
*   **Efectos Visuales Avanzados**:
    *   Texturas diurnas y nocturnas (luces de ciudad) para la Tierra.
    *   Atmósfera con brillo realista que cambia de color en el amanecer/atardecer.
    *   Nubes que se mueven sobre la superficie terrestre.
    *   Halo pulsante alrededor del Sol.
*   **Física Simplificada**:
    *   Órbitas elípticas basadas en las Leyes de Kepler (los planetas se aceleran cerca del Sol).
    *   Trayectoria curva para la sonda Voyager 1 bajo la influencia de la gravedad del Sol.
*   **Interfaz de Usuario**:
    *   Cámara orbital con zoom y seguimiento de objetos.
    *   Menú interactivo para seleccionar objetos y controlar la visibilidad de órbitas y etiquetas.
    *   Capacidad de guardar y cargar diferentes vistas de la cámara.

## Dependencias

*   **FreeGLUT**: Para la gestión de ventanas y eventos de OpenGL.
*   **MinGW (GCC)**: El proyecto está configurado para ser compilado con el compilador GCC en Windows.
*   **stb_image.h**: Librería de un solo archivo (incluida en el proyecto) para cargar las texturas.

## Cómo Compilar y Ejecutar

Este proyecto está configurado como un proyecto de Code::Blocks.

1.  Abre el archivo `SolarSystem-C-GL.cbp` con Code::Blocks.
2.  Asegúrate de tener FreeGLUT configurado en tu compilador.
3.  Compila y ejecuta el proyecto (F9).

## Controles

*   **ESPACIO**: Pausar/Reanudar la simulación.
*   **+/-**: Aumentar/Disminuir la velocidad.
*   **R**: Resetear la animación a su estado inicial.
*   **Flechas**: Orbitar la cámara alrededor del objeto seleccionado.
*   **Re Pág / Av Pág**: Acercar/Alejar la cámara (zoom).
*   **Clic Derecho**: Abrir menú para:
    *   Seguir un planeta, luna o sonda.
    *   Mostrar/Ocultar las líneas de las órbitas.
    *   Mostrar/Ocultar los nombres de los planetas.
    *   Guardar o cargar un estado de la cámara.
*   **ESC**: Salir del programa.