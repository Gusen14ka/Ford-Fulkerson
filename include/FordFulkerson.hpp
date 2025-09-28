#pragma once
#include <vector>

enum class Sign {DIR , REV, NONE};

/*
Структура для удобного хранения инофрмации о переходах
В реализации будет использоваться массив из PInfо и
индекс элемента массива - вершина графа в которую выполнен переход
*/
struct PInfo{
    PInfo() : sign(Sign::NONE), parent(-1), cap(0){}
    PInfo(Sign s, int p, long d): sign(s), parent(p), cap(d) {}
    Sign sign;
    int parent;
    long cap;
};

// Реализация метода Форда-Фалкерсона для поиска максимального потока в графе
// Применяется полный перебор вершин
std::pair<std::vector<std::vector<long>>, long> ford_fulkerson(
    std::vector<std::vector<long>> const & C, unsigned s, unsigned t);