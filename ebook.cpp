#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

class EBookManager {
public:
    // Конструктор инициализации
    EBookManager() : pages_of_user_(MAX_USERS, 0), count_at_page_(MAX_PAGES_LIMIT, 0) {}

    // Главный метод, обрабатывающий поток входящих событий типа "READ" (чтение) и "CHEER" (поддержка),
    // считывая каждый запрос и передавая управление соответствующим внутренним методам.
    void ProcessQueries() {
        int Q;
        cin >> Q;
        for (int k = 0; k < Q; ++k) {
            string event_type;
            cin >> event_type;

            if (event_type == "READ") {
                int user_id, page;
                cin >> user_id >> page;
                HandleRead(user_id, page);
            } else if (event_type == "CHEER") {
                int user_id;
                cin >> user_id;
                HandleCheer(user_id);
            }
        }
    }

private:
    // Метод, отвечающий за обработку события "READ": сохраняет последнюю прочитанную страницу пользователя,
    // увеличивает общее количество активных пользователей и обновляет статистику просмотра страниц.
    void HandleRead(int user_id, int page) {
        if (pages_of_user_[user_id] == 0) {
            pages_of_user_[user_id] = page;
            total_active_users_++;
            for (int m = 1; m <= page; ++m) {
                count_at_page_[m]++;
            }
        } else {
            int old_page = pages_of_user_[user_id];
            pages_of_user_[user_id] = page;
            for (int m = old_page + 1; m <= page; ++m) {
                count_at_page_[m]++;
            }
        }
    }

    // Метод, отвечающий за обработку события "CHEER": рассчитывает долю пользователей, находящихся на других страницах,
    // относительно общего числа активных пользователей, кроме текущего пользователя, и выводит её в консоль.
    void HandleCheer(int user_id) {
        if (pages_of_user_[user_id] == 0) {
            cout << 0.0 << endl;
            return;
        }

        if (total_active_users_ == 1) {
            cout << 1.0 << endl;
            return;
        }

        int current_page = pages_of_user_[user_id];
        int count_less = total_active_users_ - count_at_page_[current_page];
        int total_others = total_active_users_ - 1;
        double fraction = static_cast<double>(count_less) / total_others;
        cout << setprecision(6) << fraction << endl;
    }

    const int MAX_USERS{100000};          // максимальный номер пользователя
    const int MAX_PAGES_LIMIT{1000};      // максимальное количество страниц
    vector<int> pages_of_user_;            // индексированные по пользователям страницы
    vector<int> count_at_page_;            // статистика по страницам
    int total_active_users_{0};            // количество активных пользователей
};

int main() {
    EBookManager manager;
    manager.ProcessQueries();
    return 0;
}