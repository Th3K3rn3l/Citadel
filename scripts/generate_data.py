import random
import os

def generate_files(num_files):
    os.makedirs("data", exist_ok=True)
    states = ["включен", "выключен"]
    
    for i in range(1, num_files + 1):
        with open(f"data/file{i}.txt", "w", encoding="utf-8") as f:
            f.write("Датчик 1:\n")
            # Генерируем от 2 до 5 записей в одном файле
            for _ in range(random.randint(2, 5)):
                f.write(f"  Состояние: {random.choice(states)}\n")
                f.write(f"  Температура: {round(random.uniform(30.0, 50.0), 1)}\n")
                f.write(f"  Скорость: {random.randint(100, 999)} Mbit/s\n")
            
            # Добавляем некорректные данные для проверки парсера
            if i % 5 == 0:
                f.write("  Температура: NaN\n")
                f.write("  Скорость: 500 MegaBytes/s\n") # Неизвестная единица измерения

            f.write("\nДатчик 2:\n")
            for _ in range(random.randint(2, 5)):
                f.write(f"  Состояние: {random.choice(states)}\n")
                f.write(f"  Температура: {round(random.uniform(-10.0, 10.0), 1)}\n")
                f.write(f"  Скорость: {round(random.uniform(1.0, 5.0), 1)} Kbit/s\n")
            
            # Некорректные данные
            if i % 3 == 0:
                f.write("  Состояние: сломан\n")

if __name__ == "__main__":
    generate_files(20)
    print("Test data generated in 'data/' directory")