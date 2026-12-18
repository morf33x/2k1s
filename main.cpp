#include <chrono>
#include <clocale>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Vegetable.h"
#include "WeightVegetable.h"
#include "PackagedVegetable.h"
#include "GreensVegetable.h"
#include "VegetableShop.h"

using std::chrono::year;
using std::chrono::year_month_day;

/**
 * @brief Преобразовать календарную дату в строку формата DD.MM.YYYY
 * @param date Календарная дата
 * @return Строковое представление даты
 */
std::string formatDate(const year_month_day& date);

/**
 * @brief Вывести коллекцию объектов базового класса Vegetable в std::cout
 * @param title Заголовок раздела
 * @param collection Коллекция указателей на базовый класс
 */
void printVegetableCollection(const std::string& title, const std::vector<const Vegetable*>& collection);

/**
 * @brief Вывести приход и расход по выбранному товару
 * @param shop Ссылка на магазин
 * @param productName Наименование товара
 */
void printProductFlow(const VegetableShop& shop, const std::string& productName);

int main()
{
	setlocale(LC_CTYPE, "rus");

	try
	{
		// Объекты типов-наследников
		WeightVegetable potatoes("Картофель", 30.0, 55.0, 100.0, 10.0, year{ 2026 } / 12 / 1, 25.0, "Гала");
		WeightVegetable carrots("Морковь", 28.0, 48.0, 60.0, 3.0, year{ 2026 } / 12 / 2, 10.0, "Нантская");
		PackagedVegetable cherryTomatoes("Томаты черри", 110.0, 185.0, 50.0, 5.0, year{ 2026 } / 12 / 3, "пластиковый лоток", 7);
		GreensVegetable dill("Укроп", 25.0, 50.0, 40.0, 4.0, year{ 2026 } / 12 / 5, 100, true);

		// Коллекция объектов базового типа, заполненная объектами наследников
		std::vector<const Vegetable*> catalog = {
			&potatoes,
			&carrots,
			&cherryTomatoes,
			&dill
		};

		// Итерация по коллекции базового класса с выводом в std::cout
		printVegetableCollection("=== Все товары магазина (итерация по базовому классу Vegetable) ===", catalog);

		// Регистрация поступлений и продаж в магазине
		VegetableShop shop;
		shop.addProduct(potatoes);
		shop.addProduct(carrots);
		shop.addProduct(cherryTomatoes);
		shop.addProduct(dill);

		shop.sellProduct("Картофель", 35.0, year{ 2026 } / 12 / 4);
		shop.sellProduct("Картофель", 20.0, year{ 2026 } / 12 / 10);
		shop.sellProduct("Томаты черри", 18.0, year{ 2026 } / 12 / 6);
		shop.sellProduct("Укроп", 15.0, year{ 2026 } / 12 / 7);

		// Задание 1: Ассортимент на выбранный день
		const year_month_day checkDate = year{ 2026 } / 12 / 3;
		printVegetableCollection(
			"\n=== Задание 1: Ассортимент товара на " + formatDate(checkDate) + " ===",
			shop.getAssortmentOnDate(checkDate));

		// Задание 2: Приход-расход выбранного товара
		const std::string targetProduct = "Картофель";
		printProductFlow(shop, targetProduct);

		// Задание 3: Прибыль магазина по указанному товару за отчетный период
		const year_month_day periodFrom = year{ 2026 } / 12 / 1;
		const year_month_day periodTo = year{ 2026 } / 12 / 15;
		const double profit = shop.calculateProfit(targetProduct, periodFrom, periodTo);
		std::cout << std::fixed << std::setprecision(2);
		std::cout << "\n=== Задание 3: Прибыль по товару «" << targetProduct << "» за период "
			<< formatDate(periodFrom) << " - " << formatDate(periodTo) << " ===\n";
		std::cout << "Прибыль (без налогов): " << profit << " руб.\n";

		// Задание 4: Процентное соотношение хорошего и испорченного товара
		const auto quality = shop.getQualityRatio(targetProduct);
		std::cout << "\n=== Задание 4: Соотношение качества товара «" << targetProduct << "» ===\n";
		std::cout << "Хороший товар: " << quality.first << "%\n";
		std::cout << "Испорченный товар: " << quality.second << "%\n";

		// Задание 5: Количество проданного товара за отчетный период
		const double soldQty = shop.getSoldQuantity(targetProduct, periodFrom, periodTo);
		std::cout << "\n=== Задание 5: Продано товара «" << targetProduct << "» за период "
			<< formatDate(periodFrom) << " - " << formatDate(periodTo) << " ===\n";
		std::cout << "Количество проданного товара: " << soldQty << " кг\n";
	}
	catch (const std::exception& e)
	{
		std::cout << "Ошибка: " << e.what() << "\n";
		return 1;
	}

	return 0;
}

std::string formatDate(const year_month_day& date)
{
	const unsigned d = static_cast<unsigned>(date.day());
	const unsigned m = static_cast<unsigned>(date.month());
	const int y = static_cast<int>(date.year());

	return (d < 10 ? "0" : "") + std::to_string(d) + "."
		+ (m < 10 ? "0" : "") + std::to_string(m) + "."
		+ std::to_string(y);
}

void printVegetableCollection(const std::string& title, const std::vector<const Vegetable*>& collection)
{
	std::cout << title << "\n";
	for (const Vegetable* item : collection)
	{
		std::cout << " - " << item->toString() << "\n";
	}
}

void printProductFlow(const VegetableShop& shop, const std::string& productName)
{
	std::cout << "\n=== Задание 2: Приход-расход товара «" << productName << "» ===\n";
	const std::vector<StockOperation> flow = shop.getProductFlow(productName);
	for (const StockOperation& op : flow)
	{
		std::cout << " - " << op.toString() << "\n";
	}
	std::cout << std::fixed << std::setprecision(2);
	std::cout << "Итого приход: " << shop.getTotalIncoming(productName)
		<< " | Итого расход: " << shop.getTotalOutgoing(productName) << "\n";
}