import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
# Автоматически читаем данные из файла data.txt
if os.path.exists('data.txt'):
    # Читаем файл, пропуская первую строку (заголовок)
    df = pd.read_csv('data.txt', delim_whitespace=True, skiprows=1, 
                     names=['t', 'x_euler', 'y_euler', 'x_rk2', 'y_rk2'])


def plot_method(method_name, t, x, y, color_x, color_y, color_phase):
    fig, axes = plt.subplots(1, 3, figsize=(18, 5))
    fig.suptitle(f'Метод: {method_name}', fontsize=16, fontweight='bold')

    # 1. График Жертв
    axes[0].plot(t, x, color=color_x, lw=2)
    axes[0].set_title('Численность жертв x')
    axes[0].set_xlabel('Время (дни)')
    axes[0].set_ylabel('Количество')
    axes[0].grid(True, linestyle='--')

    # 2. График Хищников
    axes[1].plot(t, y, color=color_y, lw=2)
    axes[1].set_title('Численность хищников у')
    axes[1].set_xlabel('Время (дни)')
    axes[1].set_ylabel('Количество')
    axes[1].grid(True, linestyle='--')

    # 3. Фазовый портрет
    axes[2].plot(x, y, color=color_phase, lw=2)
    axes[2].set_title('Фазовый портрет')
    axes[2].set_xlabel('Жертвы (x)')
    axes[2].set_ylabel('Хищники (y)')
    axes[2].grid(True, linestyle='--')

    plt.tight_layout(rect=[0, 0.03, 1, 0.95])


# Рисуем для метода Эйлера
plot_method('Явный метод Эйлера', df['t'], df['x_euler'], df['y_euler'], 'darkviolet', 'darkviolet', 'darkviolet')

# Рисуем для метода ERK-2
plot_method('Рунге-Кутты 2', df['t'], df['x_rk2'], df['y_rk2'], 'darkviolet', 'darkviolet', 'darkviolet')

plt.show()