#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPixmap>
#include <QDebug>
#include <cmath>
#include <QTransform>
#include <QMessageBox>
#include <random>
#include <QRectF>
#include <QColor>
#include <QBrush>
#include <QPen>
#include <memory>
#include <QRandomGenerator>
#include "NivelConduccion.h"

#include <QPushButton>
#include <QGraphicsProxyWidget>
#include <QGraphicsTextItem>
#include <QFont>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Crear el juego
    juego = unique_ptr<Juego>(new Juego());

    // Crear e iniciar el nivel de conducción
    juego->iniciarNivelConduccion();

    // Obtener el nivel actual
    nivelConduccion = juego->getNivelConduccion();

    // Obtener acceso a Rigby y a los obstáculos del nivel
    rigby = nivelConduccion->getRigby();

    zonasLodosas = &nivelConduccion->getZonasLodosas();
    huecos = &nivelConduccion->getHuecos();
    potenciadores = &nivelConduccion->getPotenciadores();

    dentroZonasLodosas = &nivelConduccion->getDentroZonasLodosas();
    dentroHuecos = &nivelConduccion->getDentroHuecos();

    rivalPerseguidor = nivelConduccion->getRivalPerseguidor();
    rivalesLanzadores = &nivelConduccion->getRivalesLanzadores();
    proyectiles = &nivelConduccion->getProyectiles();

    pelota = nivelConduccion->getPelota();

    // Crear escena
    escena = new QGraphicsScene(this);
    ui->graphicsView->setScene(escena);

    //Cargar imagen de la cancha
    QPixmap imagenCancha("imagenes_PF_info2/cancha_futbol.png");

    //Agregar cancha a la escena
    QGraphicsPixmapItem* fondo = escena->addPixmap(imagenCancha);
    fondo->setZValue(-2);

    //Ajustar la cancha al tamaño de la escena
    fondo->setPos(0, 0);
    fondo->setScale(1.0);

    // Bandera de Colombia en el césped
    banderaAmarilla = escena->addRect(
        QRectF(0, 0, 45, 15),
        Qt::NoPen,
        QBrush(QColor(252, 209, 22))
        );
    banderaAmarilla->setPos(110, 300);
    banderaAmarilla->setZValue(-1);

    banderaAzul = escena->addRect(
        QRectF(0, 0, 45, 7.5),
        Qt::NoPen,
        QBrush(QColor(0, 56, 147))
        );
    banderaAzul->setPos(110, 315);
    banderaAzul->setZValue(-1);

    banderaRoja = escena->addRect(
        QRectF(0, 0, 45, 7.5),
        Qt::NoPen,
        QBrush(QColor(206, 17, 38))
        );
    banderaRoja->setPos(110, 322.5);
    banderaRoja->setZValue(-1);

    // Fondo del marcador
    fondoHUD = escena->addRect(
        QRectF(15, 5, 300, 50),
        QPen(QColor(80, 190, 120), 2),
        QBrush(QColor(10, 25, 35, 220))
        );

    fondoHUD->setZValue(10);

    // Texto del tiempo
    textoTiempo = escena->addText("TIEMPO: 120");
    textoTiempo->setDefaultTextColor(Qt::white);
    textoTiempo->setFont(QFont("Arial", 12, QFont::Bold));
    textoTiempo->setPos(30, 10);
    textoTiempo->setZValue(11);

    // Texto de los goles
    textoGoles = escena->addText("GOLES: 0");
    textoGoles->setDefaultTextColor(QColor(120, 255, 150));
    textoGoles->setFont(QFont("Arial", 12, QFont::Bold));
    textoGoles->setPos(175, 10);
    textoGoles->setZValue(11);

    // Fondo de la barra de vida
    fondoVida = escena->addRect(
        QRectF(0, 0, 110, 14),
        QPen(Qt::white, 1),
        QBrush(QColor(50, 50, 50))
        );
    fondoVida->setPos(30, 52);
    fondoVida->setZValue(12);

    // Barra de vida
    barraVida = escena->addRect(
        QRectF(0, 0, 110, 14),
        Qt::NoPen,
        QBrush(QColor(50, 220, 80))
        );
    barraVida->setPos(30, 52);
    barraVida->setZValue(13);

    // Texto de vida
    textoVida = escena->addText("VIDA: 100");
    textoVida->setDefaultTextColor(Qt::white);
    textoVida->setFont(QFont("Arial", 10, QFont::Bold));

    // Barra de vida gris
    fondoVida->setPos(30, 32);

    // Barra de vida verde
    barraVida->setPos(30, 32);

    textoVida->setPos(150, 30);
    textoVida->setZValue(13);

    spritesRival[0] = QPixmap("imagenes_PF_info2/martillo1.png");
    spritesRival[1] = QPixmap("imagenes_PF_info2/martillo2.png");

    // Cargar sprites del lanzador superior
    spritesLanzador[0] = QPixmap("imagenes_PF_info2/sprite_lanzador1.png");
    spritesLanzador[1] = QPixmap("imagenes_PF_info2/sprite_lanzador2.png");

    // Cargar sprites del lanzador inferior
    spritesLanzador[2] = QPixmap("imagenes_PF_info2/sprite_lanzador1_espalda.png");
    spritesLanzador[3] = QPixmap("imagenes_PF_info2/sprite_lanzador2_espalda.png");

    // Cargar sprites de los proyectiles
    spritesProyectil[0] = QPixmap("imagenes_PF_info2/proyectil1.png");
    spritesProyectil[1] = QPixmap("imagenes_PF_info2/proyectil2.png");

    spriteBarro = QPixmap("imagenes_PF_info2/barro._sprite.png");
    spriteHueco = QPixmap("imagenes_PF_info2/hueco_sprite.png");

    //imagenes de los potenciadores cargados y ya escalados
    spritesPotenciador[0] = QPixmap("imagenes_PF_info2/potenciador1.png").scaled(
        32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    spritesPotenciador[1] = QPixmap("imagenes_PF_info2/potenciador2.png").scaled(
        32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    spritesPotenciador[2] = QPixmap("imagenes_PF_info2/potenciador3.png").scaled(
        32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    generarPotenciadores();

    // Crear imagen del rival en el origen
    imagenRival = escena->addPixmap(spritesRival[0]);

    // Establecer su posición real en la escena
    imagenRival->setPos(
        rivalPerseguidor->getX(),
        rivalPerseguidor->getY()
        );

    imagenRival->setZValue(2);

    //generar aleatoriamente los obstaculos
    generarObstaculos();

    // Crear imágenes de los dos lanzadores
    for (unsigned int i = 0; i < rivalesLanzadores->size(); i++) {

        int indiceSprite = (i == 0) ? 0 : 2;

        QGraphicsPixmapItem* imagen =
            escena->addPixmap(spritesLanzador[indiceSprite]);

        imagen->setPos(
            (*rivalesLanzadores)[i]->getX(),
            (*rivalesLanzadores)[i]->getY()
            );

        imagenesLanzadores.push_back(imagen);

        tiemposAnimacionDisparo.push_back(0.0);
        tiemposContactoLanzadores.push_back(0.0);
    }

     imagenPelota = escena->addEllipse(
        0, 0, 16, 16,
        QPen(Qt::black),
        QBrush(Qt::white)
        );

    imagenPelota->setZValue(5);

    imagenPelota->setPos(rigby->getX() + 59, rigby->getY() + 7);

    //Cargar los sprites horizontales de Rigby
    spritesRigby.push_back(QPixmap("imagenes_PF_info2/rigby_corriendo_1.png"));
    spritesRigby.push_back(QPixmap("imagenes_PF_info2/rigby_corriendo_2.png"));
    spritesRigby.push_back(QPixmap("imagenes_PF_info2/rigby_corriendo_3.png"));

    for (unsigned int i = 0; i < spritesRigby.size(); i++){ //creamos los invertidos una sola vez y agragos a ese vector
        QTransform transformacion;
        transformacion.scale(-1, 1);

        spritesRigbyIzquierda.push_back(
            spritesRigby[i].transformed(transformacion));
    }

    //Crear el elemento gráfico de Rigby con el primer sprite
    imagenRigby = escena->addPixmap(spritesRigby[0]);

    //Posicionar a Rigby en la escena

    imagenRigby->setPos(rigby->getX(), rigby->getY());

    //Quitar barras laterales
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);


    ui->graphicsView->setInteractive(false);
    ui->graphicsView->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    ui->graphicsView->setFocusPolicy(Qt::NoFocus);

    this->setFocusPolicy(Qt::StrongFocus); //permitir que la ventana reciba evento del teclado

    temporizador = new QTimer(this);

    connect(temporizador, &QTimer::timeout, this, [this](){
        float dt = reloj.restart() / 1000.0;
        actualizarJuego(dt);
    });

    reloj.start();

    mostrarMenu();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // Si estamos en la pantalla de inicio
    if (ui->graphicsView->scene() == escenaMenu)
    {
        if (event->key() == Qt::Key_Return ||
            event->key() == Qt::Key_Enter)
        {
            iniciarPartido();
            return;
        }

        if (event->key() == Qt::Key_Escape)
        {
            close();
            return;
        }

        return;
    }

    // Si estamos jugando, controlar a Rigby
    switch (event->key())
    {
    case Qt::Key_W:
        arriba = true;
        break;

    case Qt::Key_S:
        abajo = true;
        break;

    case Qt::Key_A:
        izquierda = true;
        break;

    case Qt::Key_D:
        derecha = true;
        break;

    default:
        QMainWindow::keyPressEvent(event);
        break;
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_W:
        arriba = false;
        break;

    case Qt::Key_S:
        abajo = false;
        break;

    case Qt::Key_A:
        izquierda = false;
        break;

    case Qt::Key_D:
        derecha = false;
        break;

    default:
        QMainWindow::keyReleaseEvent(event);
        break;
    }
}


void MainWindow::comprobarRecuperacionPelota(){


    if (pelota->getEstado() == EstadoPelota::TRANSPORTADA)
        return;

    float centroRigbyX = rigby->getX() + 29.5; //centro del pixmap rigby en x
    float centroRigbyY = rigby->getY() + 14.5;//centro del pixmap rigby en y

    float centroPelotaX = pelota->getX() + 8.0; ;//centro del pixmap pelota en x
    float centroPelotaY = pelota->getY() + 8.0;//centro del pixmap pelota en y

    float dx = centroRigbyX - centroPelotaX;
    float dy = centroRigbyY - centroPelotaY;

    float distancia = sqrt(dx * dx + dy * dy); //obtener distancia de entre sus centros

    if (distancia < 35.0  && tiempoBloqueoRecuperacion <= 0.0) {
        pelota->transportarPor(rigby);
    }
}



void MainWindow::actualizarJuego(float dt)
{

    // Evitar actualizar un nivel que ya terminó
    if (nivelCompletado)
        return;
    // Actualizar el tiempo del nivel
    nivelConduccion->actualizar(dt);

    // Actualizar el HUD
    textoTiempo->setPlainText(
        QString("TIEMPO: %1")
            .arg(static_cast<int>(nivelConduccion->getTiempoRestante()))
        );

    textoGoles->setPlainText(
        QString("GOLES: %1").arg(nivelConduccion->getGoles())
        );

    // Actualizar barra de vida
    float porcentajeVida =
        static_cast<float>(rigby->getVida()) /
        rigby->getVidaMaxima();

    if (porcentajeVida < 0.0)
        porcentajeVida = 0.0;

    if (porcentajeVida > 1.0)
        porcentajeVida = 1.0;

    barraVida->setRect(
        0, 0, 110 * porcentajeVida, 14
        );

    // Actualizar texto de vida
    textoVida->setPlainText(
        QString("VIDA: %1").arg(rigby->getVida())
        );

    //Comprobar si terminó el tiempo
    if (!nivelConduccion->getActivo()) {
        nivelCompletado = true;
        temporizador->stop();

        QString resultado;

        if (nivelConduccion->getGoles() >= 4)
            resultado = "¡Colombia ganó!";
        else
            resultado = "Colombia no consiguió marcar goles suficientes";

        QMessageBox::information(
            this,
            "Fin del partido",
            QString("¡Se acabó el tiempo!\n\nGoles: %1\n\n%2")
                .arg(nivelConduccion->getGoles())
                .arg(resultado)
            );
        return;
    }

    rigby->actualizar(dt);//verificar si rigby tiene efectos temporales

    //se calcula un vector con la direccion, ej: (0,1) sería hacía abajo por las coordenadas y, (0,-1) sería en -y, o sea, hacía arriba

    float dx = 0.0;
    float dy = 0.0;

    tiempoBloqueoRecuperacion -= dt;

    if (tiempoBloqueoRecuperacion < 0.0){
        tiempoBloqueoRecuperacion = 0.0;
    }

    if (arriba)
        dy -= 1.0;

    if (abajo)
        dy += 1.0;

    if (izquierda)
        dx -= 1.0;

    if (derecha)
        dx += 1.0;

    float magnitud = sqrt(dx * dx + dy * dy);

    if (magnitud > 0.0)
    {
        dx /= magnitud; //para evitar que se mueva más rápdio en diagnoal normalizamos (magnitud de 1) ese desplazamiento
        dy /= magnitud;
    }

    if (dx != 0.0 || dy != 0.0) {
        ultimaDireccionX = dx; //guardar ultima direccion hacía donde Rigby mira
        ultimaDireccionY = dy;
    }

    float desplazamientoX = dx * rigby->getVelocidad() * dt;
    float desplazamientoY = dy * rigby->getVelocidad() * dt;

    float posicionAnteriorX = rigby->getX();
    float posicionAnteriorY = rigby->getY();

    rigby->mover(desplazamientoX, desplazamientoY);

    // Limitar movimiento horizontal
    if (rigby->getX() < 0.0)
        rigby->setX(0.0);

    if (rigby->getX() > 684.0)
        rigby->setX(684.0);

    // Limitar movimiento vertical
    if (rigby->getY() < 29.0)
        rigby->setY(29.0);

    if (rigby->getY() > 513.0)
        rigby->setY(513.0);

    // Sincronizar posición gráfica de Rigby
    imagenRigby->setPos(rigby->getX(), rigby->getY());

    // Animar a Rigby cuando se desplaza horizontalmente
    // Determinar hacia dónde está mirando Rigby así se quede quieto

    if (dx < 0.0)
        mirandoIzquierda = true;

    else if (dx > 0.0)
        mirandoIzquierda = false;

    //Comprobar si Rigby se está moviendo
    if (dx != 0.0 || dy != 0.0){

        tiempoAnimacion += dt;

        if (tiempoAnimacion >= intervaloAnimacion) {

            frameActual = (frameActual + 1) % spritesRigby.size();

            tiempoAnimacion = 0.0;
        }

    } else {

        frameActual = 0;
        tiempoAnimacion = 0.0;
    }


    float desplazamientoPelotaX = 59.0;
    float desplazamientoPelotaY = 6.5;

    //calculamos dónde debe ir la pelota explícitamente dependiendo hacía donde mira el jugador
    if (ultimaDireccionX < 0.0) {

        // Izquierda
        desplazamientoPelotaX = -16.0; //radio pelota
        desplazamientoPelotaY = 6.5;

    }
    else if (ultimaDireccionX > 0.0) {

        // Derecha
        desplazamientoPelotaX = 59.0; //ancho rigby
        desplazamientoPelotaY = 6.5;

    }
    else if (ultimaDireccionY < 0.0) {

        // Arriba
        desplazamientoPelotaX = 21.5;
        desplazamientoPelotaY = -16.0;

    }
    else if (ultimaDireccionY > 0.0) {

        // Abajo
        desplazamientoPelotaX = 21.5;
        desplazamientoPelotaY = 29.0;

    }

    // Actualizar la lógica del rival
    rivalPerseguidor->actualizar(dt);

    // Actualizar su representación gráfica
    imagenRival->setPos(
        rivalPerseguidor->getX(),
        rivalPerseguidor->getY()
        );

    tiempoAnimacionRival += dt; // continuar con la animacion del rival

    // Actualizar proyectiles, animaciones y comprobar impactos
    // Actualizar lanzadores y generar proyectiles
    for (unsigned int i = 0; i < rivalesLanzadores->size(); i++) {

        (*rivalesLanzadores)[i]->actualizar(dt);

        // Actualizar duración de la animación de disparo
        if (tiemposAnimacionDisparo[i] > 0.0) {

            tiemposAnimacionDisparo[i] -= dt;

            if (tiemposAnimacionDisparo[i] <= 0.0) {

                tiemposAnimacionDisparo[i] = 0.0;

                int spriteNormal = (i == 0) ? 0 : 2;

                imagenesLanzadores[i]->setPixmap(
                    spritesLanzador[spriteNormal]
                    );
            }
        }

        // Comprobar si puede disparar
        if ((*rivalesLanzadores)[i]->estaListoParaAtacar()) {

            proyectiles->push_back(
                (*rivalesLanzadores)[i]->atacar(rigby)
                );

            if (proyectiles->back() != nullptr) {

                // Cambiar sprite del lanzador
                int spriteDisparo = (i == 0) ? 1 : 3;

                imagenesLanzadores[i]->setPixmap(
                    spritesLanzador[spriteDisparo]
                    );

                tiemposAnimacionDisparo[i] = 0.3;

                // Crear imagen del proyectil
                QGraphicsPixmapItem* imagen =
                    escena->addPixmap(spritesProyectil[0]);

                imagen->setScale(0.4);

                imagen->setPos(
                    proyectiles->back()->getX(),
                    proyectiles->back()->getY()
                    );

                imagenesProyectiles.push_back(imagen);

                // Inicializar datos de animación
                framesProyectiles.push_back(0);
                tiemposAnimacionProyectiles.push_back(0.0);
            }
            else {
                proyectiles->pop_back();
            }
        }
    }


    // Comprobar colisiones de Rigby con los lanzadores
    for (unsigned int i = 0; i < rivalesLanzadores->size(); i++) {

        // Actualizar tiempo de espera entre daños
        if (tiemposContactoLanzadores[i] > 0.0) {

            tiemposContactoLanzadores[i] -= dt;

            if (tiemposContactoLanzadores[i] < 0.0)
                tiemposContactoLanzadores[i] = 0.0;
        }

        if (imagenRigby->collidesWithItem(imagenesLanzadores[i])) {

            // Impedir que Rigby atraviese el lanzador
            rigby->setX(posicionAnteriorX);
            rigby->setY(posicionAnteriorY);

            imagenRigby->setPos(
                rigby->getX(),
                rigby->getY()
                );

            if (tiemposContactoLanzadores[i] <= 0.0) {

                rigby->recibirDanio(2);

                tiemposContactoLanzadores[i] = 1.0;

            }
        }
    }

    // Eliminar proyectiles que ya impactaron o salieron de la cancha
    for (int i = static_cast<int>(proyectiles->size()) - 1; i >= 0; i--) {

        // Actualizar posición lógica
        (*proyectiles)[i]->actualizar(dt);

        // Actualizar posición gráfica
        imagenesProyectiles[i]->setPos(
            (*proyectiles)[i]->getX(),
            (*proyectiles)[i]->getY()
            );

        bool eliminar = false;

        // Comprobar impacto contra Rigby
        if (imagenesProyectiles[i]->collidesWithItem(imagenRigby) &&
            rigby->getVida() > 0) {

            (*proyectiles)[i]->impactar(rigby);

            qDebug() << "¡RIGBY RECIBIO UN PROYECTIL!";
            qDebug() << "Vida restante:" << rigby->getVida();

            eliminar = true;
        }

        // Eliminar proyectiles que salen de la cancha
        if ((*proyectiles)[i]->getX() < -20 ||
            (*proyectiles)[i]->getX() > 780 ||
            (*proyectiles)[i]->getY() < -20 ||
            (*proyectiles)[i]->getY() > 590) {

            eliminar = true;
        }

        if (!eliminar) {

            // Actualizar animación del proyectil
            tiemposAnimacionProyectiles[i] += dt;

            if (tiemposAnimacionProyectiles[i] >= 0.12) {

                framesProyectiles[i] = (framesProyectiles[i] + 1) % 2;

                tiemposAnimacionProyectiles[i] = 0.0;

                imagenesProyectiles[i]->setPixmap(
                    spritesProyectil[framesProyectiles[i]]
                    );

                imagenesProyectiles[i]->setScale(0.4);
            }
        }

        // Eliminar proyectil lógico y gráfico
        if (eliminar) {

            escena->removeItem(imagenesProyectiles[i]);
            delete imagenesProyectiles[i];

            proyectiles->erase(proyectiles->begin() + i); //eliminar objeto lógico mediante su unique_ptr

            imagenesProyectiles.erase(imagenesProyectiles.begin() + i); //eliminar la representacion gráfica
            framesProyectiles.erase(framesProyectiles.begin() + i);
            tiemposAnimacionProyectiles.erase(
                tiemposAnimacionProyectiles.begin() + i
                );
        }
    }

    if (tiempoAnimacionRival >= 0.2) {
        frameRival = (frameRival + 1) % 2;
        tiempoAnimacionRival = 0.0;

        imagenRival->setPixmap(spritesRival[frameRival]);
    }

    // Mostrar el sprite correspondiente a Rigby
    if (mirandoIzquierda)
        imagenRigby->setPixmap(spritesRigbyIzquierda[frameActual]);
    else
        imagenRigby->setPixmap(spritesRigby[frameActual]);

    comprobarColisionZonaLodosa();

    comprobarColisionHueco();

    comprobarColisionPotenciador();

    // Comprobar si Rigby perdió toda su vida
    if (rigby->getVida() <= 0) {

        nivelCompletado = true;
        temporizador->stop();

        textoVida->setPlainText("VIDA: 0");

        barraVida->setRect(0, 0, 0, 14);

        QMessageBox::information(
            this,
            "Fin del partido",
            "¡Rigby se quedó sin vida!\n\n"
            "Colombia no pudo completar el partido"
            );

        return;
    }

    //Controlar la reaparición de potenciadores
    if (potenciadores->empty()) {

        if (tiempoReaparicionPotenciador > 0.0) {

            tiempoReaparicionPotenciador -= dt;
        }
        else {

            // Crear un nuevo objeto lógico dentro de NivelConduccion
            nivelConduccion->generarPotenciadores();

            // Crear su representación gráfica
            generarPotenciadores();
        }
    }

    // Animar el potenciador mientras esté en la cancha
    if (!potenciadores->empty() && !imagenesPotenciadores.empty()) {

        tiempoAnimacionPotenciador += dt;

        if (tiempoAnimacionPotenciador >= intervaloAnimacionPotenciador) {

            framePotenciador = (framePotenciador + 1) % 3;

            tiempoAnimacionPotenciador -= intervaloAnimacionPotenciador;

            imagenesPotenciadores[0]->setPixmap(
                spritesPotenciador[framePotenciador]
                );
        }
    }
    else {

        framePotenciador = 0;
        tiempoAnimacionPotenciador = 0.0;
    }

    // Comprobar si Rigby acaba de marcar un gol
    if (nivelConduccion->comprobarVictoria()) {

        // Reiniciar la pelota en el campo
        rigby->setX(350); //devolver a rigby a su campo
        rigby->setY(285);

        // Actualizar su posición gráfica
        imagenRigby->setPos(rigby->getX(), rigby->getY());

        // Reiniciar las teclas presionadas
        arriba = false;
        abajo = false;
        izquierda = false;
        derecha = false;

        // Reiniciar la dirección de Rigby
        ultimaDireccionX = 1.0;
        ultimaDireccionY = 0.0;
        mirandoIzquierda = false;

        // Colocar la pelota detrás de Rigby
        pelota->reiniciarEn(50,300);

        // Actualizar inmediatamente su representación gráfica
        imagenPelota->setPos(
            pelota->getX(),
            pelota->getY()
            );

        // Pausar mientras aparece el mensaje
        temporizador->stop();

        //agreggar una animacion como de cosas en el arco

        reloj.restart();
        temporizador->start(16);
    }

    // Actualizar posición gráfica de Rigby
    imagenRigby->setPos(rigby->getX(), rigby->getY());

    // Actualizar pelota según su estado
    if (pelota->getEstado() == EstadoPelota::TRANSPORTADA) {

        // Calcular posición deseada de la pelota respecto a Rigby
        float pelotaX = rigby->getX() + desplazamientoPelotaX;
        float pelotaY = rigby->getY() + desplazamientoPelotaY;

        // Limitar la pelota a los bordes de la cancha
        if (pelotaX < 0.0)
            pelotaX = 0.0;
        else if (pelotaX > 784.0)
            pelotaX = 784.0;

        if (pelotaY < 0.0)
            pelotaY = 0.0;
        else if (pelotaY > 584.0)
            pelotaY = 584.0;

        // Convertir nuevamente a desplazamientos respecto a Rigby
        desplazamientoPelotaX = pelotaX - rigby->getX();
        desplazamientoPelotaY = pelotaY - rigby->getY();

        pelota->actualizarPosicionTransportada(
            desplazamientoPelotaX,
            desplazamientoPelotaY
            );

    }
    else {

        // La pelota se mueve independientemente de Rigby
        pelota->actualizar(dt);

        // Comprobar si Rigby puede recuperarla
        comprobarRecuperacionPelota();
    }

    // Actualizar representación gráfica de la pelota
    imagenPelota->setPos(pelota->getX(), pelota->getY());
}


void MainWindow::comprobarColisionZonaLodosa()
{

    for (size_t i = 0; i < imagenesZonasLodosas.size(); i++) {

        if (imagenRigby->collidesWithItem(imagenesZonasLodosas[i])) {

            // Aplicar lentitud mientras permanezca dentro
            (*zonasLodosas)[i]->afectar(rigby);

            if (!(*dentroZonasLodosas)[i]) {
                (*dentroZonasLodosas)[i] = true;
            }
        }
        else {

            if ((*dentroZonasLodosas)[i]) {
                (*dentroZonasLodosas)[i] = false;
            }
        }
    }
}



void MainWindow::comprobarColisionHueco()
{
    for (size_t i = 0; i < imagenesHuecos.size(); i++) {

        if (imagenRigby->collidesWithItem(imagenesHuecos[i])) {

            // Solo aplicar el efecto al entrar por primera vez
            if (!(*dentroHuecos)[i]) {

                (*dentroHuecos)[i] = true;

                (*huecos)[i]->afectar(rigby);

                // Desprender la pelota si Rigby la transportaba
                if (pelota->getEstado() == EstadoPelota::TRANSPORTADA) {

                    pelota->desprender(
                        -100.0 * ultimaDireccionX,
                        -100.0 * ultimaDireccionY
                        );

                    tiempoBloqueoRecuperacion = 0.5;
                }
            }
        }
        else {

            // Detectar cuando Rigby sale del hueco
            if ((*dentroHuecos)[i]) {
                (*dentroHuecos)[i] = false;
            }
        }
    }
}





void MainWindow::generarObstaculos()
{
    // Crear las imágenes de las zonas lodosas
    QPixmap barroEscalado = spriteBarro.scaled(
        100, 70,
        Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation
        );

    for (unsigned int i = 0; i < zonasLodosas->size(); i++) {

        QGraphicsPixmapItem* imagen = escena->addPixmap(barroEscalado);

        imagen->setPos(
            (*zonasLodosas)[i]->getX(), //posicion de cada objeto lógico y colorcar su imagen
            (*zonasLodosas)[i]->getY()
            );

        imagen->setShapeMode(QGraphicsPixmapItem::MaskShape);

        imagenesZonasLodosas.push_back(imagen);
    }

    // Crear las imágenes de los huecos
    QPixmap huecoEscalado = spriteHueco.scaled(
        65, 50,
        Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation
        );

    for (unsigned int i = 0; i < huecos->size(); i++) {

        QGraphicsPixmapItem* imagen = escena->addPixmap(huecoEscalado);

        imagen->setPos(
            (*huecos)[i]->getX(),
            (*huecos)[i]->getY()
            );

        imagen->setShapeMode(QGraphicsPixmapItem::MaskShape);

        imagenesHuecos.push_back(imagen);
    }
}



void MainWindow::generarPotenciadores()
{
    // Comprobar que exista un potenciador lógico
    if (potenciadores->empty())
        return;

    // Evitar crear dos imágenes del mismo potenciador
    if (!imagenesPotenciadores.empty())
        return;

    // Obtener el potenciador que ya creó NivelConduccion
    float x = (*potenciadores)[0]->getX();
    float y = (*potenciadores)[0]->getY();

    // Crear su representación gráfica
    QGraphicsPixmapItem* imagen = escena->addPixmap(spritesPotenciador[0]);

    imagen->setPos(x, y);
    imagen->setZValue(3);

    imagenesPotenciadores.push_back(imagen);
}



void MainWindow::comprobarColisionPotenciador()
{
    if (potenciadores->empty())
        return;

    QRectF rectRigby(
        rigby->getX(),
        rigby->getY(),
        59,
        29
        );

    QRectF rectPotenciador(
        (*potenciadores)[0]->getX(),
        (*potenciadores)[0]->getY(),
        (*potenciadores)[0]->getAncho(),
        (*potenciadores)[0]->getAlto()
        );

    if (rectRigby.intersects(rectPotenciador)) {

        if ((*potenciadores)[0]->recoger(rigby)) {

            // Retirar la imagen de la escena
            escena->removeItem(imagenesPotenciadores[0]);
            delete imagenesPotenciadores[0];

            // Eliminar el objeto lógico del vector del nivel
            potenciadores->erase(potenciadores->begin()); //eliminar primer elemento del vector al que apunta potenciadores, como sus elementos son
            // unique_ptr al eliminarlo también se destruye el objeto lógico

            // Eliminar la imagen de su vector
            imagenesPotenciadores.erase(imagenesPotenciadores.begin());

            // Iniciar el tiempo de espera para generar otro
            tiempoReaparicionPotenciador = intervaloReaparicionPotenciador;
        }
    }
}




void MainWindow::mostrarMenu()
{
    escenaMenu = new QGraphicsScene(this);
    escenaMenu->setSceneRect(0, 0, 800, 600);

    // Fondo
    QPixmap fondo("imagenes_PF_info2/foto_fondo_menu.png");

    if (!fondo.isNull()) {
        QGraphicsPixmapItem* imagenFondo = escenaMenu->addPixmap(
            fondo.scaled(800, 600, Qt::IgnoreAspectRatio,
                         Qt::SmoothTransformation)
            );

        imagenFondo->setZValue(-1);
    } else {
        escenaMenu->setBackgroundBrush(QColor(25, 65, 45));
    }

    // Título
    QGraphicsTextItem* titulo = escenaMenu->addText(
        "¡COLOMBIA CAMPEÓN!"
        );

    titulo->setDefaultTextColor(Qt::yellow);
    titulo->setFont(QFont("Arial", 30, QFont::Bold));
    titulo->setPos(190, 100);

    // Opción iniciar
    QGraphicsTextItem* iniciar = escenaMenu->addText(
        "PRESIONA ENTER PARA INICIAR"
        );

    iniciar->setDefaultTextColor(Qt::white);
    iniciar->setFont(QFont("Arial", 20, QFont::Bold));
    iniciar->setPos(210, 300);

    // Opción salir
    QGraphicsTextItem* salir = escenaMenu->addText(
        "PRESIONA ESC PARA SALIR"
        );

    salir->setDefaultTextColor(Qt::white);
    salir->setFont(QFont("Arial", 20, QFont::Bold));
    salir->setPos(230, 365);

    ui->graphicsView->setScene(escenaMenu);
    ui->graphicsView->setFocus();
}



void MainWindow::iniciarPartido()
{
    ui->graphicsView->setScene(escena);

    reloj.restart();
    temporizador->start(16);
}
