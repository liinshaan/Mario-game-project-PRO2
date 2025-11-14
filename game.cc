/**
 * @file game.cc
 * @brief Implementació de la classe Game i la lògica principal del joc.
 */
#include "game.hh"
using namespace pro2;   

// Definició de la secció base del mapa (plataformes, muntanyes, núvols, tubs, caixes i monedes)
const std::vector<Platform> Game::base_platforms = {
    Platform(0, 500, 300, 320),
    Platform(160, 250, 250, 261),
    Platform(250, 390, 200, 211),
    Platform(500, 600, 250, 261),
    Platform(650, 750, 230, 241),
    Platform(850, 950, 230, 241),
    Platform(700, 1400, 300, 320)
};

const std::vector<Mountain> Game::base_mountains = {
    Mountain({90, 282}),
    Mountain({380, 300}),
    Mountain({850, 290}),
    Mountain({1100, 282})
};

const std::vector<Cloud> Game::base_clouds = {
    Cloud({100, 100}),
    Cloud({260, 50}),
    Cloud({400, 150}),
    Cloud({100 + 1 * 400, 100 + 1}),
    Cloud({260 + 1 * 400, 50 + 1}),
    Cloud({400 + 1 * 400, 150 + 1}),
    Cloud({100 + 2 * 400, 100 + 2}),
    Cloud({260 + 2 * 400, 50 + 2}),
    Cloud({400 + 2 * 400, 150 + 2})
};

const std::vector<Pipes> Game::base_pipes = {
    Pipes({440, base_platforms[0].top() - 10}),
    Pipes({260, base_platforms[0].top() - 10}),
    Pipes({1100, base_platforms[0].top() - 10})
};

const std::vector<Box> Game::base_boxes = {
    Box({200, base_platforms[1].top() + 2}, BoxType::Mushroom),        
    Box({130, base_platforms[1].top() + 2}, BoxType::Coin),
    Box({300, base_platforms[2].top() + 2}, BoxType::Follower),        
    Box({890, base_platforms[5].top() + 2}, BoxType::Follower)
};

const std::vector<Coin> Game::base_coins = {
    Coin({230, base_platforms[0].top()}, {1, 0}, 1),
    Coin({190, base_platforms[1].top()}, {1, 0}, 1),
    Coin({300, base_platforms[2].top()}, {1, 0}, 1),
    Coin({430, base_platforms[2].top()}, {-1, 0}, 1),
    Coin({150, base_platforms[0].top()}, {-1, 0}, 1),
    Coin({220, base_platforms[1].top()}, {1, 0}, 1),
    Coin({300, base_platforms[2].top()}, {1, 0}, 1),
    Coin({700, base_platforms[4].top()}, {1, 0}, 1),
    Coin({750, base_platforms[5].top()}, {1, 0}, 1),
    Coin({880, base_platforms[6].top()}, {-1, 0}, 1),
    Coin({900, base_platforms[5].top()}, {1, 0}, 1),
    Coin({920, base_platforms[5].top()}, {-1, 0}, 1),
    Coin({1200, base_platforms[6].top()}, {1, 0}, 1),
    Coin({970, base_platforms[6].top()}, {1, 0}, 1),
    Coin({1000, base_platforms[6].top()}, {-1, 0}, 1)
};


// Constructor del joc: inicialitza tots els objectes i genera el mapa repetit
Game::Game(int width, int height)
    : mario_({100, 300}, Keys::Left, Keys::Right, Keys::Up),
      counter(0),
      finished_(false),
      paused_(false),
      no_lives(false) 
{
    // Inicialitza les vides de Mario (cors)
    heart_.push_back(Heart({410, 20}));
    heart_.push_back(Heart({400, 20}));
    heart_.push_back(Heart({390, 20}));

    // Paràmetres per repetir el mapa diverses vegades, en aquest cas 3 
    const int num_sections = 3;
    const int section_width = 1300;

    // Genera tantes seccions com s'indica a num_sections, desplaçant cada element en X
    for (int i = 0; i < num_sections; ++i) {
        const int offset_x = i * section_width;

        add_platforms(offset_x);   // Afegeix plataformes a la secció
        add_coins(offset_x);       // Afegeix monedes a la secció
        add_pipes(offset_x);       // Afegeix tubs a la secció
        add_clouds(offset_x);      // Afegeix núvols a la secció (ara també afegeix núvols extra)
        add_boxes(offset_x);       // Afegeix caixes a la secció
        add_mountains(offset_x);   // Afegeix muntanyes a la secció
    }

    add_objects_finder(); // Afegeix tots els objectes als seus finders per optimitzar la cerca dins la càmera
}

// Afegeix totes les plataformes d'una secció amb un desplaçament X
void Game::add_platforms(int offset_x){
    for (const Platform& p : base_platforms) {
        platforms_.push_back(Platform(
            p.left() + offset_x,
            p.right() + offset_x,
            p.top(),
            p.bottom()
        ));
    }
}

// Afegeix tots els núvols d'una secció amb un desplaçament X
void Game::add_clouds(int offset_x){
    for (const Cloud& c : base_clouds) {
        Pt pos = c.pos();
        cloud_.push_back(Cloud({pos.x + offset_x, pos.y}));
        cloud_finder_.add(&cloud_.back());
    }
}

// Afegeix totes les caixes d'una secció amb un desplaçament X
void Game::add_boxes(int offset_x){
    for (const Box& b : base_boxes) {
        Pt pos = b.pos();
        box_.push_back(Box({pos.x + offset_x, pos.y}, b.type()));
    }
}

// Afegeix tots els tubs d'una secció amb un desplaçament X
void Game::add_pipes(int offset_x){
    for (const Pipes& p : base_pipes) {
        Pt pos = p.pos();
        pipes_.push_back(Pipes({pos.x + offset_x, pos.y}));
    }
}

// Afegeix totes les muntanyes d'una secció amb un desplaçament X
void Game::add_mountains(int offset_x){
    for (const Mountain& m : base_mountains) {
        Pt pos = m.pos();
        mountain_.push_back(Mountain({pos.x + offset_x, pos.y}));
    }
}

// Afegeix totes les monedes d'una secció amb un desplaçament X
void Game::add_coins(int offset_x){
    for (const Coin& c : base_coins) {
        Pt pos = c.pos();
        coin_.push_back(Coin({pos.x + offset_x, pos.y}, c.speed(), c.value()));
    }
}

// Afegeix tots els objectes als seus respectius finders per optimitzar la cerca dins la càmera
void Game::add_objects_finder(){
    for (Cloud& c : cloud_) {
        cloud_finder_.add(&c);
    }
    for (Pipes& p : pipes_) {
        pipes_finder_.add(&p);
    }
    for (Mountain& m : mountain_) {
        mountain_finder_.add(&m);
    }
    for (Box& b : box_) {
        box_finder_.add(&b);
    }
    for (Coin& c : coin_) {
        coin_finder_.add(&c);
    }
    for (Platform& p : platforms_) {
        platform_finder_.add(&p);
    }
}

// Processa les tecles premudes per l'usuari (pausa, sortir, etc.)
void Game::process_keys(pro2::Window& window) {
    if (window.is_key_down(Keys::Escape)) {
        finished_ = true; // Si es prem Escape, acaba el joc
        return;
    }
    if (window.was_key_pressed('P')) {
        paused_ = !paused_; // Si es prem 'P', pausa o reprèn el joc
        return;
    }
}

// Actualitza i gestiona col·lisions amb bolets (mushrooms)
void Game::update_mushrooms(pro2::Window& window, std::set<Mushroom*>& nearby_mushroom, std::set<Pipes*>& nearby_pipes, std::set<Platform*>& nearby_platforms){
    for (Mushroom* m : nearby_mushroom) {
        m->update(window, nearby_platforms, nearby_pipes, mario_.pos());
        mushroom_finder_.update(m);

        // Si Mario col·lisiona amb un bolet
        if (collision(mario_.get_rect(), m->get_rect())) {
            mushroom_finder_.remove(m);
            // Si és un bolet clàssic i Mario no ha crescut, el fa créixer (només la primera vegada)
            if (m->type() == MushroomType::Classic && !mario_.is_grown()) {
                mario_.change_size();
            } else counter += 5; // Si ja és gran, suma punts
            // Si és un follower, li treu una vida
            if (m->type() == MushroomType::Follower && !heart_.empty()) {
                heart_.pop_front();
            }
        }
    }
}

// Actualitza i gestiona col·lisions amb monedes (coins)
void Game::update_coins(pro2::Window& window, std::set<Coin*>& nearby_coin, std::set<Pipes*>& nearby_pipes, std::set<Platform*>& nearby_platforms){
    for (Coin* c : nearby_coin) {
        c->update(window, nearby_platforms, nearby_pipes);
        coin_finder_.update(c);

        // Les monedes temporals (de les caixes) valen 3 punts extra
        if (c->is_temporary()) {
            if (c->lifetime_frames() == 0) {
                coin_finder_.remove(c);
                counter += (c->value() + 3); 
            }
        } else {
            // Si Mario recull una moneda normal, suma punts
            if (collision(mario_.get_rect(), c->get_rect())) {
                coin_finder_.remove(c);
                counter += c->value();
            }
        }
    }
}

// Obre una caixa i genera la recompensa corresponent (moneda, bolet, follower)
void Game::open_box(Box& b){
    if (b.type() == BoxType::Coin) {
        pro2::Pt coin_pos = {b.pos().x, b.pos().y - 10};
        coin_.push_back(Coin(coin_pos, {0, 0}));
        coin_.back().set_lifetime(60);
        coin_finder_.add(&coin_.back());
        
    } else if (b.type() == BoxType::Mushroom || b.type() == BoxType::Follower) {
        pro2::Pt mush_pos = {b.pos().x, b.pos().y - 15};
        int mushroom_type = (b.type() == BoxType::Mushroom) ? 0 : 1; 
        mushroom_.push_back(Mushroom(mush_pos, {1, 0}, mushroom_type));
        mushroom_finder_.add(&mushroom_.back());
    }
}

// Gestiona la interacció de Mario amb les caixes (mystery box de monedes o bolets)
void Game::update_boxes(pro2::Window& window,std::set<Box*>& nearby_boxes){ 
    for (Box* b : nearby_boxes) {
        b->update_animation();
        // Si Mario colpeja la caixa des de sota
        if (!b->touched() && b->is_touching_from_below(mario_.get_rect(), mario_.speed().y)) {
            b->set_touched(true);
            b->activate();
            mario_.set_grounded(true);

            // Inicia animació de la caixa
            b->start_animation();
            open_box(*b); // Genera la recompensa
        }
    }
}

// Actualitza tots els objectes del joc (física, col·lisions, recollida d'objectes, etc.)
void Game::update_objects(pro2::Window& window) {
    pro2::Rect cam_rect = window.camera_rect();
    const Pt mario_pos = mario_.pos();
    pro2::Rect mario_rect = mario_.get_rect();

    // Consulta només els objectes dins de la càmera
    std::set<Mushroom*> nearby_mushroom = mushroom_finder_.query(cam_rect);
    std::set<Coin*> nearby_coins = coin_finder_.query(cam_rect);
    std::set<Pipes*> nearby_pipes = pipes_finder_.query(cam_rect);
    std::set<Platform*> nearby_platforms = platform_finder_.query(cam_rect);
    std::set<Box*> nearby_boxes = box_finder_.query(cam_rect);

    // Actualitza Mario
    mario_.update(window, nearby_platforms, nearby_pipes, nearby_boxes);

    // Actualitza bolets, monedes i caixes propers
    update_mushrooms(window,nearby_mushroom,nearby_pipes,nearby_platforms);
    update_coins(window,nearby_coins,nearby_pipes,nearby_platforms);
    update_boxes(window,nearby_boxes);

    // Actualitza la posició segura de Mario (per tornar-hi si cau)
    mario_.update_safe_position();

    // Comprova si Mario ha caigut i li treu una vida si cal
    if (mario_.fell_this_frame()) {
        if  (!heart_.empty()) {
            heart_.pop_front();
            mario_.last_safe_pos();
        }
    }

    // Si no queden vides, marca el joc com a acabat i en pausa
    if (heart_.empty()) {
        no_lives = true;
        paused_ = true;
    }
}

// Actualitza la càmera perquè segueixi a Mario dins dels límits del mapa
void Game::update_camera(pro2::Window& window) {
    const Pt pos = mario_.pos();
    const Pt cam = window.camera_center();
    
    const int left = cam.x - window.width() / 4 - 20;
    const int right = cam.x + window.width() / 4;

    int dx = 0, dy = 0;
    if (pos.x > right) {
        dx = pos.x - right;
    } else if (pos.x < left) {
        dx = pos.x - left;
    }
    window.move_camera({dx, dy});
}

// Actualitza l'estat del joc (tecles, càmera, objectes)
void Game::update(pro2::Window& window) {
    process_keys(window);
    if (!paused_ && !no_lives) {
        update_camera(window);
        update_objects(window); 
    }
}

// Pinta tots els objectes del joc a la finestra
void Game::paint(pro2::Window& window) {
    pro2::Rect cam_rect = window.camera_rect();
    
    window.clear(sky_blue);

    // Pinta els cors (vides) a la cantonada superior dreta
    Pt camera_pos = window.topleft();
    int i = 0;
    double heart_scale = 1.5;
    auto it_heart = heart_.begin();

    while (it_heart != heart_.end()) {
        Pt heart_pos = {camera_pos.x + window.width() - 65 + i * 22, camera_pos.y + 10};
        it_heart->paint_scaled(window, heart_pos, heart_scale);
        ++it_heart;
        ++i;
    }

    // Pinta núvols, muntanyes, tubs, plataformes, Mario, marcador de monedes, bolets, caixes i monedes
    std::set<Cloud*> nearby_cloud = cloud_finder_.query(cam_rect);
    for (const Cloud* c : nearby_cloud) {
        c->paint(window);
    }

    std::set<Mountain*> nearby_mountain = mountain_finder_.query(cam_rect);
    for (const Mountain* m : nearby_mountain) {
        m->paint(window);
    }

    std::set<Pipes*> nearby_pipes = pipes_finder_.query(cam_rect);
    for (const Pipes* p : nearby_pipes) {
        p->paint(window);
    }
    
    std::set<Platform*> nearby_platforms = platform_finder_.query(cam_rect);
    for (const Platform* p : nearby_platforms) {
        p->paint(window);
    }

    mario_.paint(window);
    
    pro2::Pt counter_cam_pos = {30,20};
    paint_number(window, counter_cam_pos, counter, 3); // Pinta el marcador de monedes
    
    std::set<Mushroom*> nearby_mushroom = mushroom_finder_.query(cam_rect);
    for (const Mushroom* m : nearby_mushroom) {
        m->paint(window);
    }
    
    int frames_per_change = 30;
    int frame_mod = (window.frame_count() / frames_per_change) % 2;
    for (int i = 0; i < box_.size(); ++i) {
        if (!box_[i].touched()) box_[i].paint_box(window, frame_mod);
        else box_[i].paint_box(window, 2);
    }
    
    std::set<Coin*> nearby_coin = coin_finder_.query(cam_rect);
    for (const Coin* c : nearby_coin) {
        c->paint(window);
    }

    // Pinta "PAUSED" o "GAME OVER" segons l'estat del joc
    Pt screen_game_over = {
        window.width() / 2 - 75,
        window.height() / 2 
    };

    Pt screen_pause = {
        window.width() / 2 - 50,
        window.height() / 2 
    };

    if (paused_ && !no_lives) {
        paint_word(window, {screen_pause.x - 45, screen_pause.y}, "PAUSED", 5);
    }

    if (no_lives) {
        paint_word(window, {screen_game_over.x - 45, screen_game_over.y}, "GAME OVER", 5);
    }
}