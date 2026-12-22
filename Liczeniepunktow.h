#pragma once

#include <string>
#include <vector>
#include <cstddef>

class Liczeniepunktow {
private:
    static constexpr std::size_t MAX_WYNIKOW = 5;
    std::string m_filename;
    std::vector<int> m_wyniki;

public:
    Liczeniepunktow(const std::string& filename = "wyniki.txt");

    void wczytaj();
    void zapisz() const;
    void dodajWynik(int punkty);

    const std::vector<int>& getWyniki() const { return m_wyniki; }
};