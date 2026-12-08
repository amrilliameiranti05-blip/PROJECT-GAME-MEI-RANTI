Pt spawnFood(const Snake& pl, const vector<Snake>& en) {
    vector<Pt> freeCells;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            if (!reach[y][x]) continue;
            Pt p{x, y};
            if (onSnake(pl, p)) continue;
            bool occ = false;
            for (auto& e : en) if (onSnake(e, p)) { occ = true; break; }
            if (!occ) freeCells.push_back(p);
        }
    if (freeCells.empty()) return {1, 1};
    return freeCells[rnd((int)freeCells.size())];
}

Snake makeEnemy(const Snake& pl, const vector<Snake>& others) {
    Snake e;
    int dxs[4] = {1, -1, 0, 0}, dys[4] = {0, 0, 1, -1};
    for (int attempt = 0; attempt < 800; attempt++) {
        int minDist = attempt < 600 ? 10 : 4;
        Pt h{rnd(W), rnd(H)};
        int d = rnd(4);
        Pt dir{dxs[d], dys[d]};
        Pt b1{h.x - dir.x, h.y - dir.y};
        Pt b2{h.x - 2 * dir.x, h.y - 2 * dir.y};
        bool ok = true;
        for (Pt p : {h, b1, b2}) {
            if (p.x < 0 || p.y < 0 || p.x >= W || p.y >= H || !reach[p.y][p.x] || onSnake(pl, p)) { ok = false; break; }
            for (auto& o : others) if (onSnake(o, p)) { ok = false; break; }
            if (!ok) break;
        }
        if (!ok) continue;
        if (abs(h.x - pl.body.front().x) + abs(h.y - pl.body.front().y) < minDist) continue;
        e.body = {h, b1, b2};
        e.dir = dir;
        return e;
    }
    e.body = {{W - 3, 2}, {W - 4, 2}, {W - 5, 2}};
    e.dir = {1, 0};
    return e;
}

// ---------- gambar ----------
void drawCell(int x, int y, int pair, const char* txt = "  ") {
    attron(COLOR_PAIR(pair));
    mvaddstr(y + 2, x * 2 + 1, txt);
    attroff(COLOR_PAIR(pair));
}

void drawSnake(const Snake& s, int c1, int c2) {
    for (size_t i = 0; i < s.body.size(); i++) {
        int pr = (i % 2 == 0) ? c1 : c2;
        drawCell(s.body[i].x, s.body[i].y, pr, i == 0 ? "oo" : "  ");
    }
}

void draw(int lv, int eaten, int delay, const Snake& pl, const vector<Snake>& en, Pt food) {
    erase();
    mvprintw(0, 1, "LEVEL %d   Makanan: %d/%d   Kecepatan: %.1f   [P] pause  [Q] keluar",
             lv, eaten, TARGET[lv], 1000.0 / delay);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            if (wallg[y][x]) drawCell(x, y, P_WALL);
    drawCell(food.x, food.y, P_FOOD);
    for (size_t i = 0; i < en.size(); i++) {
        int pr = P_E1 + (int)(i % 3);
        drawSnake(en[i], pr, pr);
    }
    drawSnake(pl, P_YEL, P_ORG);   // ular pemain: kuning & oren
    refresh();
}
