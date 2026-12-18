# Arkanoid (C++ / SFML 3)

## O grze

Projekt jest implementacją klasycznej gry zręcznościowej Arkanoid napisanej obiektowo w języku C++ z wykorzystaniem biblioteki graficznej SFML 3.1.0.

Celem gracza jest odbijanie piłki za pomocą ruchomej paletki u dołu ekranu i zniszczenie wszystkich bloków ułożonych w górnej części planszy. Zniszczenie wszystkich bloków oznacza wygraną, natomiast utrata wszystkich piłek kończy rozgrywkę porażką.

<p align="center">
  <img width="480" alt="screenzgry" src="https://github.com/user-attachments/assets/7684cc59-705a-46f3-b25e-8dcb6ba23fff" />
</p>

### Główne mechaniki gry

- Bloki o różnej liczbie punktów życia (HP): Plansza składa się z siatki 6 na 7 bloków (42 cegiełki). W zależności od wiersza bloki mają od 1 do 3 punktów życia i odpowiadające im kolory: 3 HP – niebieski (najwyższy wiersz), 2 HP – żółty (dwa kolejne wiersze), 1 HP – czerwony (cztery dolne wiersze). Każde trafienie zmniejsza HP bloku o 1, aktualizuje jego kolor i dodaje 10 punktów do wyniku.
- Wiele piłek: Po całkowitym zniszczeniu bloku istnieje 20% szans na pojawienie się dodatkowej piłki nad paletką. Piłki, które wypadną poniżej dolnej krawędzi okna, są usuwane, a gra kończy się dopiero wtedy, gdy z ekranu zniknie ostatnia piłka.
- Pauza oraz zapis i wczytywanie stanu gry: Podczas gry można wstrzymać rozgrywkę lub zapisać jej dokładny stan (wynik, pozycję paletki, położenie i prędkości wszystkich piłek oraz pozostałe bloki wraz z ich HP) do pliku zapis.txt, a następnie wczytać go z menu głównego.
- Historia ostatnich wyników: Po zakończeniu gry (przegrana, wygrana lub wyjście przez ESC) wynik jest zapisywany do pliku wyniki.txt, który przechowuje do 5 ostatnich rezultatów i wyświetla je w menu w zakładce Ostatnie wyniki.

## Menu i sterowanie

<p align="center">
  <img width="480" alt="menuglowne" src="https://github.com/user-attachments/assets/4fef566b-6ae0-4b6d-8b13-99e6c7bffdf6" />
</p>

- Strzałka w górę / strzałka w dół – nawigacja po menu głównym.
- Enter – zatwierdzenie wybranej opcji w menu lub powrót z ekranu sterowania i wyników.
- A / D lub strzałka w lewo / strzałka w prawo – ruch paletki w lewo i w prawo.
- P – włączenie lub wyłączenie pauzy.
- F5 – zapis aktualnego stanu gry do pliku zapis.txt.
- ESC – w trakcie gry zapisuje wynik i wraca do menu głównego; na ekranach sterowania i wyników wraca do menu.

<p align="center">
  <img width="480" alt="sterowanie" src="https://github.com/user-attachments/assets/1fef18f7-e019-41df-a61f-dc5b76691602" />
</p>

<p align="center">
  <img width="480" alt="wyniki" src="https://github.com/user-attachments/assets/4ce7b039-cc87-48ad-b002-e0b9a32b367f" />
</p>

## Streszczenie działania programu

Głównym plikiem aplikacji jest plik main.cpp, który tworzy okno SFML (640 na 480, limit 60 FPS), obiekty Menu, HUD, Game oraz Liczeniepunktow, a następnie uruchamia główną pętlę gry.

W każdej iteracji pętli głównej wykonywane są trzy etapy:
1. Obsługa zdarzeń (window.pollEvent) – zamknięcie okna, zmiana rozmiaru okna oraz reakcja na klawiaturę.
2. Aktualizacja logiki (game.update(dt)) – działa w stanie AppState::Playing, gdy gra nie jest zapauzowana: przesuwa paletkę i piłki, wykrywa kolizje ze ścianami, paletką i blokami, usuwa zniszczone bloki oraz piłki poza ekranem, aktualizuje wynik w HUD i sprawdza warunek wygranej (game.isVictory()) lub przegranej (game.getPilki().empty()).
3. Renderowanie (window.clear / rysowanie / window.display) – rysuje ekran odpowiedni dla aktualnego stanu (Menu, Game razem z HUD, ekran sterowania lub listę wyników).

## Struktura klas i opis funkcji

### Game (Game.h, Game.cpp)
Główny kontroler rozgrywki zarządzający paletką, piłkami, siatką bloków i punktacją.
- Stałe planszy i funkcja pomocnicza: ILOSC_KOLUMN, ILOSC_WIERSZY, ROZMIAR_BLOKU_Y, ODSTEP_BLOKU, PROMIEN_PILKI oraz obliczRozmiarBloku(float width), która wylicza szerokość i wysokość cegiełki dopasowaną do szerokości okna.
- Game(float width, float height) – ustawia paletkę, tworzy początkową piłkę oraz generuje siatkę bloków z odpowiednim poziomem HP.
- update(sf::Time dt) – wylicza współczynnik czasu dtScale, obsługuje ruch paletki, porusza wszystkie piłki, sprawdza kolizje ze ścianami, paletką i blokami, nalicza punkty, losuje pojawienie się dodatkowych piłek i usuwa zniszczone bloki oraz piłki poza ekranem.
- render(sf::RenderTarget& target) – rysuje wszystkie aktywne bloki, paletkę i piłki.
- isVictory() const – zwraca true, gdy wszystkie bloki zostały zniszczone (bloki.empty()).
- Gettery i settery: getPaletka(), getPilki(), getBloki(), getWidth(), getPunkty(), setPunkty(int p).

### Paletka (Paletka.h, Paletka.cpp)
Reprezentuje paletkę sterowaną przez gracza (przechowuje pozycję, wymiary, prędkość i obiekt sf::RectangleShape).
- Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc) – inicjalizuje wymiary, punkt odniesienia na środku prostokąta, pozycję oraz kolor.
- moveLeft(float dtScale) i moveRight(float dtScale) – przesuwają paletkę w lewo lub w prawo proporcjonalnie do dtScale.
- setPosition(sf::Vector2f pos) – ustawia nową pozycję paletki (używane np. przy wczytywaniu gry).
- clampToBounds(float width) – pilnuje, aby paletka nie wyszła poza lewą i prawą krawędź okna.
- draw(sf::RenderTarget& target) const – rysuje paletkę.
- Gettery: getX(), getY(), getSzerokosc(), getWysokosc().

### Pilka (Pilka.h, Pilka.cpp)
Reprezentuje piłkę (pozycja, składowe prędkości vx i vy, promień oraz obiekt sf::CircleShape).
- Pilka(float x, float y, float vx, float vy, float radius) – ustawia promień, środek obiektu, pozycję startową i biały kolor.
- reset(sf::Vector2f pos, sf::Vector2f vel) – ustawia zadaną pozycję i wektor prędkości.
- move(float dtScale) – aktualizuje współrzędne piłki na podstawie prędkości i dtScale.
- bounceX() i bounceY() – odwracają kierunek ruchu w osi X lub Y.
- collideWalls(float width) – obsługuje odbicia od lewej, prawej i górnej krawędzi ekranu.
- collidePaddle(const Paletka& p) – sprawdza zderzenie z górną powierzchnią paletki (gdy piłka spada w dół) i odbija ją w górę.
- draw(sf::RenderTarget& target) const – rysuje piłkę.
- Gettery: getX(), getY(), getVx(), getVy(), getRadius(), getShape().

### Stone (Stone.h, Stone.cpp)
Reprezentuje pojedynczą cegiełkę na planszy; dziedziczy po sf::RectangleShape.
- Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L) – ustawia pozycję, rozmiar, obramowanie, początkową liczbę punktów życia L oraz kolor.
- trafienie() – zmniejsza m_punktyZycia o 1, aktualizuje kolor i oznacza blok jako zniszczony (m_jestZniszczony = true), gdy HP spadnie do 0.
- aktualizujKolor() – dobiera kolor wypełnienia z tablicy m_colorLUT na podstawie aktualnego HP.
- draw(sf::RenderTarget& target) const – rysuje blok, jeśli nie został zniszczony.
- isDestroyed() const i getHP() const – zwracają informację o zniszczeniu i liczbie pozostałych punktów życia.

### GameState (GameState.h, GameState.cpp)
Odpowiada za odtwarzanie stanu rozgrywki (korzysta ze struktur pomocniczych BallData i BlockData).
- capture(...) – pobiera aktualny stan gry: wynik, pozycję paletki, wszystkie piłki oraz niezniszczone bloki.
- saveToFile(const std::string& filename) const – zapisuje przechwycony stan do pliku tekstowego (zapis.txt).
- loadFromFile(const std::string& filename) – wczytuje zapisany stan gry z pliku tekstowego.
- apply(...) – odtwarza w grze pozycję paletki, listę piłek oraz bloki o odpowiednich wymiarach i HP.
- getScore() const – zwraca wczytany wynik punktowy.

### Liczeniepunktow (Liczeniepunktow.h, Liczeniepunktow.cpp)
Zarządza historią 5 ostatnich wyników zapisywanych w pliku (wyniki.txt).
- Liczeniepunktow(const std::string& filename = "wyniki.txt") – zapamiętuje ścieżkę pliku i od razu wczytuje zapisane wyniki.
- wczytaj() – odczytuje maksymalnie MAX_WYNIKOW (5) wyników z pliku.
- zapisz() const – zapisuje listę wyników do pliku.
- dodajWynik(int punkty) – dodaje najnowszy wynik na początek listy, pilnuje limitu 5 wpisów i zapisuje zmiany na dysku.
- getWyniki() const – zwraca aktualną listę wyników.

### Menu (Menu.h, Menu.cpp)
Obsługuje nawigację po menu głównym, ekran sterowania oraz wyświetlanie listy ostatnich wyników.
- Menu(float width, float height) – wczytuje czcionkę arial.ttf oraz przygotowuje pozycje menu głównego i ekranu sterowania.
- przesunG() i przesunD() – przesuwają podświetlenie wybranej opcji w menu w górę lub w dół (z zawijaniem na krawędziach listy).
- getSelectedItem() const – zwraca indeks aktualnie wybranej opcji (0–4).
- setScores(const std::vector<int>& wyniki, float width, float height) – buduje obiekty sf::Text dla listy ostatnich wyników.
- draw(...) const, drawControls(...) const, drawScores(...) const – rysują odpowiednio menu główne, ekran sterowania oraz ekran wyników.

### HUD (HUD.h, HUD.cpp)
Odpowiada za wyświetlanie bieżącego wyniku gracza w trakcie rozgrywki.
- HUD() – ładuje czcionkę arial.ttf i konfiguruje napis Wynik: 0 w lewym górnym rogu ekranu.
- setScore(int score) – aktualizuje treść wyświetlanego wyniku.
- draw(sf::RenderTarget& target) const – rysuje wynik na ekranie podczas gry.




