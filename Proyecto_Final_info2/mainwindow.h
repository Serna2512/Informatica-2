
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

using namespace std;

#include "Juego.h"
#include <QMainWindow>
#include <QGraphicsScene>
#include <QPixmap>
#include <QGraphicsPixmapItem>
#include <QGraphicsEllipseItem>
#include <QKeyEvent>
#include <QTimer>
#include <QElapsedTimer>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QFont>

#include <vector>
#include <memory>

#include "Rigby.h"
#include "Pelota.h"
#include "ZonaLodosa.h"
#include "Hueco.h"
#include "RivalPerseguidor.h"
#include "RivalLanzador.h"
#include "Proyectil.h"
#include "Potenciador.h"
#include "NivelConduccion.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void mostrarMenu();
    void iniciarPartido();

private:

    QGraphicsScene* escenaMenu;

    QGraphicsRectItem* banderaAmarilla;
    QGraphicsRectItem* banderaAzul;
    QGraphicsRectItem* banderaRoja;

    //visualiza vida de rigby
    QGraphicsRectItem* fondoVida;
    QGraphicsRectItem* barraVida;
    QGraphicsTextItem* textoVida;

    // Juego es propietario del nivel
    unique_ptr<Juego> juego;

    // Puntero al nivel actual, no es propietario
    NivelConduccion* nivelConduccion = nullptr;

    Rigby* rigby = nullptr;
    QGraphicsPixmapItem* imagenRigby;

    vector<QPixmap> spritesRigby;
    vector<QPixmap> spritesRigbyIzquierda;
    bool mirandoIzquierda = false;


    // Crear balón
    QGraphicsEllipseItem* imagenPelota;
    Pelota* pelota = nullptr;

    float ultimaDireccionX = 1.0;
    float ultimaDireccionY = 0.0;
    float tiempoBloqueoRecuperacion = 0.0;


    unsigned short int frameActual = 0;
    float tiempoAnimacion = 0.0;
    float intervaloAnimacion = 0.12;


    // Rival perseguidor
    RivalPerseguidor* rivalPerseguidor = nullptr;
    QGraphicsPixmapItem* imagenRival;

    QPixmap spritesRival[2];
    unsigned short int frameRival = 0;
    float tiempoAnimacionRival = 0.0;


    // Rival lanzador
    const vector<unique_ptr<RivalLanzador>>* rivalesLanzadores = nullptr;
    vector<unique_ptr<Proyectil>>* proyectiles = nullptr;

    // Sprites del rival lanzador
    QPixmap spritesLanzador[4];

    // Imágenes de los dos lanzadores
    vector<QGraphicsPixmapItem*> imagenesLanzadores;
    vector<float> tiemposContactoLanzadores;

    // Tiempo de animación del disparo de cada lanzador
    vector<float> tiemposAnimacionDisparo;


    // Imágenes de los proyectiles
    QPixmap spritesProyectil[2];
    vector<QGraphicsPixmapItem*> imagenesProyectiles;

    vector<int> framesProyectiles;
    vector<float> tiemposAnimacionProyectiles;


    // Potenciadores
    vector<unique_ptr<Potenciador>>* potenciadores = nullptr;
    vector<QGraphicsPixmapItem*> imagenesPotenciadores;

    QPixmap spritesPotenciador[3];

    int framePotenciador = 0;
    float tiempoAnimacionPotenciador = 0.0;
    float intervaloAnimacionPotenciador = 0.2;

    void generarPotenciadores();
    void comprobarColisionPotenciador();

    float tiempoReaparicionPotenciador = 0.0;
    float intervaloReaparicionPotenciador = 8.0;


    Ui::MainWindow *ui;
    QGraphicsScene *escena;

    QTimer *temporizador;
    QElapsedTimer reloj;

    bool arriba = false;
    bool abajo = false;
    bool izquierda = false;
    bool derecha = false;

    void actualizarJuego(float dt);

    void comprobarRecuperacionPelota();

    bool nivelCompletado = false;


    // Obstáculos lodosos
    const vector<unique_ptr<ZonaLodosa>>* zonasLodosas = nullptr;
    vector<QGraphicsPixmapItem*> imagenesZonasLodosas;
    QPixmap spriteBarro;


    // Huecos
    const vector<unique_ptr<Hueco>>* huecos = nullptr;
    vector<QGraphicsPixmapItem*> imagenesHuecos;
    QPixmap spriteHueco;

    void generarObstaculos();

    vector<bool>* dentroZonasLodosas = nullptr;
    vector<bool>* dentroHuecos = nullptr;

    void comprobarColisionZonaLodosa();
    void comprobarColisionHueco();

    // Información del partido
    QGraphicsTextItem* textoTiempo;
    QGraphicsTextItem* textoGoles;
    QGraphicsRectItem* fondoHUD;


protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
};

#endif // MAINWINDOW_H
