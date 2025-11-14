# Mario PRO2

**Projecte desenvolupat per Linshan Yang com a part de l’assignatura de Programació 2 (PRO2) a la FIB - UPC.**

## 📌 Introducció

Aquest projecte és un videojoc 2D inspirat en el clàssic **Super Mario**, desenvolupat amb l’objectiu de posar en pràctica els conceptes apresos a l’assignatura PRO2. El jugador controla en Mario, qui ha d’interactuar amb diversos elements de l'entorn per superar desafiaments, recollir objectes i evitar enemics.

## 🎮 Característiques principals

- **Moviment bàsic de Mario**: caminar cap a l'esquerra/dreta i saltar.
- **Interacció amb l'entorn**:
  - Plataformes i tubs pels quals pot caminar i saltar.
  - **Bolets clàssics** que el fan créixer (només el primer).
    Si agafa més bolets clàssics li suma 5 punts. 
  - **Monedes** que sumen punts visibles a la pantalla.
  - **Caixes misterioses** que poden contenir:
    - Monedes
    - Bolets clàssics
    - Bolets followers (enemics)
  - **Bolets followers** que persegueixen Mario i li resten vides si el toquen.
- **Càmera dinàmica**: segueix Mario mentre es desplaça pel nivell.
- **Elements visuals**: núvols, muntanyes i cors (representen les vides restants).
- **Sistema de puntuació**: comptador de monedes.
- **Gestió de vides**: perdre vides en caure o per contacte amb enemics.
- **Pantalles de pausa i Game Over.**

## 🧱 Estructura del projecte

El codi està organitzat per classes que representen cada component del joc:

- `Game`: gestiona el flux principal del joc (lògica, càmera, renderitzat).
- `Mario`: gestiona el personatge, moviments, estat (petit o gran) i col·lisions.
- `Platform`: defineix les plataformes.
- `Pipes`: representa les canonades.
- `Box`: caixes misterioses amb interacció especial.
- `Mushroom`: inclou tant els bolets clàssics com els followers.
- `Coin`: objectes per recollir punts.
- `Heart`, `Cloud`, `Mountain`: elements decoratius.

## 🕹 Controls

- ⬅️ Fletxa esquerra: moure cap a l'esquerra  
- ➡️ Fletxa dreta: moure cap a la dreta  
- ⬆️ Fletxa amunt: saltar  
- `P`: pausar/reprendre el joc  
- `ESC`: sortir del joc  

## 🎯 Objectiu

Recull bolets i monedes per sumar punts i sobreviu el màxim de temps possible. Evita els bolets followers i no caiguis de les plataformes. Utilitza les caixes misterioses estratègicament per obtenir beneficis o enfrontar desafiaments.

---

**🔧 Requisits i execució**

> descomprimir archiu TGZ
> README 
> mirar vídeo 
> pots entrar al index que es un HTML del doxyfile
> fer make 

---

**© 2025 Linshan Yang – UPC FIB PRO2**
