// --- CONFIGURACIÓN DE PINES ---
#define stepX1 47 
#define dirX1  46 
#define stepX2 49 
#define dirX2  48 
#define limitPinX 39 

#define stepY  51 
#define dirY   50 
#define limitPinY 38 

#define stepZ  45 
#define dirZ   44 
#define limitPinZ 37 

#define motorInterfaceType 1 

// --- PARÁMETROS DE MOVIMIENTO ---
const int VEL_MAX = 2200;
const int ACEL = 1800;
const int VEL_HOMING = 1800;

// IMPORTANTE: Distancia para alejarse de los sensores tras el homing
const long DIST_SEGURIDAD = -45000; // -4000 * 32 = -128000  
const long DIST_SEGURIDAD_Y = -50000; // -6000 * 32 = -192000

// Eje Z: 0 es el botón (arriba). 400 es "vuelo". 3500 es "presionar".
const long Z_SEGURIDAD = 25000; // 850 * 32 = 27200   
const long Z_PRESIONAR = 20000; // 1500 * 32 = 48000
const long Z_CONTACTO = 30000;