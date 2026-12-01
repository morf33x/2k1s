#include <iostream>
#include "Matrix.h"
#include "Generator.h"
#include "RandomGenerator.h"
#include "IStreamGenerator.h"
#include "ConstantGenerator.h"
#include "ZeroGenerator.h"
#include "Task1.h"
#include "Task2.h"

using namespace miit::algebra;

enum GeneratorType
{
	Random = 1,
	Keyboard,
	Constant,
	Zero
};

/**
 * @brief Выполнить задания 1 и 2 с выбранным генератором
 * @param mat Ссылка на матрицу
 * @param generator Ссылка на генератор значений
 */
void runExercises(Matrix<int>& mat, const Generator& generator);

int main()
{
	setlocale(LC_ALL, "rus");
	try
	{
		int n = 0, m = 0;
		std::cout << "=== Вариант 10 ===\n";
		std::cout << "Введите число строк (n): ";
		std::cin >> n;
		std::cout << "Введите число столбцов (m): ";
		std::cin >> m;

		Matrix<int> mat(n, m);

		int choice = 0;
		std::cout << "\nВыберите способ заполнения матрицы:\n";
		std::cout << Random << " - Случайными числами\n";
		std::cout << Keyboard << " - Вводом с клавиатуры\n";
		std::cout << Constant << " - Одним конкретным числом\n";
		std::cout << Zero << " - Нулями\n";
		std::cout << "Ваш выбор: ";
		std::cin >> choice;

		switch (choice)
		{
		case Random:
		{
			int min = 0, max = 0;
			std::cout << "Введите минимальное значение: ";
			std::cin >> min;
			std::cout << "Введите максимальное значение: ";
			std::cin >> max;

			if (min > max)
			{
				throw std::invalid_argument("Минимум не может быть больше максимума");
			}

			RandomGenerator generator(min, max);
			runExercises(mat, generator);
			break;
		}

		case Keyboard:
		{
			std::cout << "Введите элементы матрицы через пробел:\n";
			IStreamGenerator generator(std::cin);
			runExercises(mat, generator);
			break;
		}

		case Constant:
		{
			int value = 0;
			std::cout << "Введите число: ";
			std::cin >> value;
			ConstantGenerator generator(value);
			runExercises(mat, generator);
			break;
		}

		case Zero:
		{
			ZeroGenerator generator;
			runExercises(mat, generator);
			break;
		}

		default:
			throw std::invalid_argument("Неверный пункт меню");
		}
	}
	catch (const std::exception& e)
	{
		std::cout << "Ошибка: " << e.what() << "\n";
		return 1;
	}

	return 0;
}

void runExercises(Matrix<int>& mat, const Generator& generator)
{
	// Задание 1
	Task1 task1(mat, generator);
	const Matrix<int> initialMatrix = mat;
	std::cout << "\nИсходная матрица:\n" << mat;

	const Matrix<int>& res1 = task1.solve();
	std::cout << "\nПосле задания 1 (замена нулевых элементов каждого столбца):\n" << res1;

	// Задание 2 (используем ту же исходную матрицу без повторного ввода)
	ZeroGenerator zerog;
	Task2 task2(mat, zerog);
	mat = initialMatrix;
	const Matrix<int>& res2 = task2.solve();
	std::cout << "\nПосле задания 2 (вставка столбца из нулей после максимума по модулю):\n" << res2;
}
