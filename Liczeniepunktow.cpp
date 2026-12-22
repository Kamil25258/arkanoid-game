#include "Liczeniepunktow.h"
#include <fstream>

Liczeniepunktow::Liczeniepunktow(const std::string& filename)
    : m_filename(filename)
{
    wczytaj();
}

void Liczeniepunktow::wczytaj() {
    m_wyniki.clear();
    std::ifstream file(m_filename);
    int w;
    while (file >> w) {
        m_wyniki.push_back(w);
        if (m_wyniki.size() == MAX_WYNIKOW) {
            break;
        }
    }
}

void Liczeniepunktow::zapisz() const {
    std::ofstream file(m_filename);
    for (int w : m_wyniki) {
        file << w << "\n";
    }
}

void Liczeniepunktow::dodajWynik(int punkty) {
    m_wyniki.insert(m_wyniki.begin(), punkty);
    if (m_wyniki.size() > MAX_WYNIKOW) {
        m_wyniki.pop_back();
    }
    zapisz();
}