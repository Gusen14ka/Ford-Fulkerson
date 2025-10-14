#include "FordFulkerson.hpp"
#include <cstddef>
#include <limits>
#include <vector>

#include "Logger.hpp"

#define LOG Logger::getInstance()

std::pair<std::vector<std::vector<long>>, long> ford_fulkerson(
    std::vector<std::vector<long>> const & C, unsigned s, unsigned t)
{
    unsigned p = C.size();

    if (p <= 1) {
        LOG.error("Given circuit consists of less than two elements.");

        throw std::invalid_argument("Given circuit consists of less than two elements");
    }

    const long INF = std::numeric_limits<long>::max();
    
    // Матрица максимального потока
    std::vector<std::vector<long>> F(p, std::vector<long>(p, 0));

    while(true){
        /*
        S - массив представляющий множество вершин в текущей
        аугментальной цепи

        N - массив представляющий множество рассмотренных вершин

        P - массив переходов, представляет собой аугментальную цепь
        */
        std::vector<unsigned> S(p, 0), N(p, 0);
        std::vector<PInfo> P(p, PInfo());

        S[s] = 1;
        P[s] = PInfo(Sign::DIR, -1, INF);

        while(true){
            // Флаг "расширения множества" S
            bool is_expended = false;
            for(size_t v = 0; v < p; ++v){
                // Берём только те, до которых дошёл поток,
                //  но мы ещё не рассмотрели
                if(S[v] == 1 && N[v] == 0){
                    // Рассмотрим все возможные прямые пути
                    for(size_t u = 0; u < p; ++u){
                        // Берём те, в которых ещё не были
                        // до которых вообще есть пусть
                        // в которых есть остаточная ёмкость
                        if(S[u] == 0 && C[v][u] > 0 && C[v][u] > F[v][u]){
                            auto pref_cap = P[v].cap;
                            auto remain_cap = C[v][u] - F[v][u];
                            P[u] = PInfo(Sign::DIR, v, std::min(pref_cap, remain_cap));
                            S[u] = 1;
                            is_expended = true;
                        }
                    }
                    // Рассмотрим все возможные обратные пути
                    for(size_t u = 0; u < p; ++u){
                        // Берём те, в которых ещё не были на этой итерации внутреннего while
                        // до которых вообще есть пусть
                        // но, до которых мы уже доводили поток на прошлых итерациях внутреннего while,
                        if(S[u] == 0 && C[u][v] > 0 && F[u][v]){
                            auto pref_cap = P[v].cap;
                            P[u] = PInfo(Sign::REV, v, std::min(pref_cap, F[u][v]));
                            S[u] = 1;
                            is_expended = true;
                        }
                    }
                    // Отмечаем узел, как рассмотренный
                    N[v] = 1;
                }
            }

            // Если дошли до стока -> восстанавливаем аугментальную цепь
            // и увеличиваем поток
            if(S[t]){
                auto cap = P[t].cap;
                unsigned vert = t;
                while(vert != s){
                    // Прямые проходы увеличивают ёмкость
                    // Обратные проходы - уменьшают
                    if(P[vert].sign == Sign::DIR){
                        F[P[vert].parent][vert] += cap;                        }
                    else{
                        F[vert][P[vert].parent] -= cap;
                    }
                    vert = P[vert].parent;
                }
                // Выходим из внутреннего while
                // Попадаем в конец итерации внешнего while
                // -> начинаем новую итерацию
                break;
            }

            // Если на итерации внтруенного while
            // не было расширения аугментальной цепи
            // алгоритм завершён
            if(!is_expended){
                long max_flow = 0;
                for(size_t u = 0; u < p; ++u){
                    max_flow += F[s][u];
                }
                return {F, max_flow};
            }
        }
    }
}