#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

const double alpha = 0.4;     // Высокий ежегодный прирост мальков
const double beta = 0.001;    // Активное потребление щуками
const double gamma = 0.6;     // Смертность щук
const double delta = 0.0008;  // Рост популяции щук

struct State {
    double x;
    double y;
};

State f(State s) {
    return {
        (alpha - beta * s.y) * s.x,
        (-gamma + delta * s.x) * s.y
    };
}

int main() {
    system("COLOR F0");
    setlocale(LC_ALL, "RU");

    double t = 0;
    double t_end = 365.0;  // Уменьшим время для наглядности
    double h = 0.1;
    double eps = 0.01;     // Малое отклонение (1%)

    // Рассчитываем равновесные значения
    double x_star = gamma / delta;  // Равновесное количество жертв
    double y_star = alpha / beta;   // Равновесное количество хищников

    std::cout << "Равновесные значения:" << std::endl;
    std::cout << "x* = " << x_star << " (жертвы)" << std::endl;
    std::cout << "y* = " << y_star << " (хищники)" << std::endl;
    std::cout << "Отклонение eps = " << eps * 100 << "%" << std::endl;
    std::cout << std::endl;

  
    State s_eq_rk2 = { x_star, y_star };

   
    State s_pert_rk2 = {
        x_star * (1.0 + eps),  
        y_star * (1.0 - eps)   
    };

    
    State s_pert2_rk2 = {
        x_star * (1.0 - eps),  
        y_star * (1.0 + eps)   
    };

    std::ofstream out("C:\\Users\\DELL\\Desktop\\график\\data.txt");
    out << "t x_eq y_eq x_pert1 y_pert1 x_pert2 y_pert2" << std::endl;

    std::cout << "Начальные условия:" << std::endl;
    std::cout << "Равновесие: x0=" << s_eq_rk2.x << ", y0=" << s_eq_rk2.y << std::endl;
    std::cout << "Отклонение 1: x0=" << s_pert_rk2.x << " (+" << eps * 100 << "%), y0="
        << s_pert_rk2.y << " (-" << eps * 100 << "%)" << std::endl;
    std::cout << "Отклонение 2: x0=" << s_pert2_rk2.x << " (-" << eps * 100 << "%), y0="
        << s_pert2_rk2.y << " (+" << eps * 100 << "%)" << std::endl;
    std::cout << std::endl;

    while (t <= t_end) {
        // Записываем данные для всех трёх случаев
        out << t << " "
            << s_eq_rk2.x << " " << s_eq_rk2.y << " "
            << s_pert_rk2.x << " " << s_pert_rk2.y << " "
            << s_pert2_rk2.x << " " << s_pert2_rk2.y << std::endl;

        // Метод Рунге-Кутты 2 для равновесного состояния
        State K1_eq = f(s_eq_rk2);
        State input_K2_eq = {
            s_eq_rk2.x + h * K1_eq.x,
            s_eq_rk2.y + h * K1_eq.y
        };
        State K2_eq = f(input_K2_eq);
        s_eq_rk2.x += (h / 2.0) * (K1_eq.x + K2_eq.x);
        s_eq_rk2.y += (h / 2.0) * (K1_eq.y + K2_eq.y);

        // Метод Рунге-Кутты 2 для первого возмущённого состояния
        State K1_pert = f(s_pert_rk2);
        State input_K2_pert = {
            s_pert_rk2.x + h * K1_pert.x,
            s_pert_rk2.y + h * K1_pert.y
        };
        State K2_pert = f(input_K2_pert);
        s_pert_rk2.x += (h / 2.0) * (K1_pert.x + K2_pert.x);
        s_pert_rk2.y += (h / 2.0) * (K1_pert.y + K2_pert.y);

        // Метод Рунге-Кутты 2 для второго возмущённого состояния
        State K1_pert2 = f(s_pert2_rk2);
        State input_K2_pert2 = {
            s_pert2_rk2.x + h * K1_pert2.x,
            s_pert2_rk2.y + h * K1_pert2.y
        };
        State K2_pert2 = f(input_K2_pert2);
        s_pert2_rk2.x += (h / 2.0) * (K1_pert2.x + K2_pert2.x);
        s_pert2_rk2.y += (h / 2.0) * (K1_pert2.y + K2_pert2.y);

        t += h;
    }

    out.close();

    std::cout << "Результаты:" << std::endl;
    std::cout << "1. При точном равновесии (x*, y*) значения остаются постоянными" << std::endl;
    std::cout << "2. При малых отклонениях система начинает циклические колебания" << std::endl;
    std::cout << "3. Амплитуда колебаний пропорциональна величине начального отклонения" << std::endl;
    std::cout << "4. Система НЕ возвращается к равновесию, а переходит в устойчивый цикл" << std::endl;
    std::cout << std::endl;
    std::cout << "Вывод: Модель Лотки-Вольтерры демонстрирует НЕустойчивое равновесие - " << std::endl;
    std::cout << "любое малое отклонение выводит систему на циклическую орбиту." << std::endl;
    std::cout << std::endl;
    std::cout << "Данные успешно сохранены в data.txt" << std::endl;

    return 0;
}
