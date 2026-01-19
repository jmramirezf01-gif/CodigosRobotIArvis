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
const int VEL_MAX = 800;
const int ACEL = 300;
const int VEL_HOMING = 300;

// IMPORTANTE: Distancia para alejarse de los sensores tras el homing
const long DIST_SEGURIDAD = -4000; 
const long DIST_SEGURIDAD_Y = -6000; 

// Eje Z: 0 es el botón (arriba). 400 es "vuelo". 3500 es "presionar".
const long Z_SEGURIDAD = 850;   
const long Z_PRESIONAR = 1500;