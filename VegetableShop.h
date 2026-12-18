#pragma once
#include "Vegetable.h"
#include "StockOperation.h"
#include <chrono>
#include <string>
#include <utility>
#include <vector>

/**
 * @brief Класс учета ассортимента, движения товаров и прибыли овощного магазина
 */
class VegetableShop
{
private:
	/**
	 * @brief Коллекция партий овощей базового типа
	 */
	std::vector<Vegetable*> products;

	/**
	 * @brief Журнал операций прихода и расхода
	 */
	std::vector<StockOperation> operations;

public:
	/**
	 * @brief Конструктор по умолчанию
	 */
	VegetableShop() = default;

	/**
	 * @brief Принять партию товара со склада в магазин
	 * @param product Ссылка на объект товара
	 */
	void addProduct(Vegetable& product);

	/**
	 * @brief Зарегистрировать продажу указанного товара
	 * @param productName Наименование товара
	 * @param quantity Продаваемое количество
	 * @param saleDate Дата продажи
	 * @throw std::invalid_argument Если дата некорректна, товара нет в наличии или количества недостаточно
	 */
	void sellProduct(
		const std::string& productName,
		const double quantity,
		const std::chrono::year_month_day& saleDate);

	/**
	 * @brief Получить все партии товаров магазина
	 * @return Вектор константных указателей на базовый класс Vegetable
	 */
	std::vector<const Vegetable*> getAllProducts() const;

	/**
	 * @brief Задание 1: Получить ассортимент доступного товара на выбранный день
	 * @param date Выбранная дата
	 * @return Список товаров, поступивших не позже указанной даты и имеющих остаток
	 * @throw std::invalid_argument Если дата некорректна
	 */
	std::vector<const Vegetable*> getAssortmentOnDate(const std::chrono::year_month_day& date) const;

	/**
	 * @brief Задание 2: Получить историю прихода и расхода выбранного товара
	 * @param productName Наименование товара
	 * @return Вектор операций прихода и расхода по товару
	 */
	std::vector<StockOperation> getProductFlow(const std::string& productName) const;

	/**
	 * @brief Получить суммарный приход выбранного товара
	 * @param productName Наименование товара
	 * @return Общее поступившее количество
	 */
	double getTotalIncoming(const std::string& productName) const;

	/**
	 * @brief Получить суммарный расход (продажи) выбранного товара
	 * @param productName Наименование товара
	 * @return Общее проданное количество
	 */
	double getTotalOutgoing(const std::string& productName) const;

	/**
	 * @brief Задание 3: Рассчитать прибыль магазина (без учета налогов) по товару за период
	 * @param productName Наименование товара
	 * @param from Начальная дата отчетного периода (включительно)
	 * @param to Конечная дата отчетного периода (включительно)
	 * @return Сумма прибыли в рублях
	 * @throw std::invalid_argument Если даты некорректны или начальная дата позже конечной
	 */
	double calculateProfit(
		const std::string& productName,
		const std::chrono::year_month_day& from,
		const std::chrono::year_month_day& to) const;

	/**
	 * @brief Задание 4: Получить процентное соотношение хорошего и испорченного товара
	 * @param productName Наименование товара
	 * @return Пара {процент хорошего товара, процент испорченного товара}
	 * @throw std::invalid_argument Если товар не найден в магазине
	 */
	std::pair<double, double> getQualityRatio(const std::string& productName) const;

	/**
	 * @brief Задание 5: Получить количество проданного товара за отчетный период
	 * @param productName Наименование товара
	 * @param from Начальная дата отчетного периода (включительно)
	 * @param to Конечная дата отчетного периода (включительно)
	 * @return Количество проданного товара
	 * @throw std::invalid_argument Если даты некорректны или начальная дата позже конечной
	 */
	double getSoldQuantity(
		const std::string& productName,
		const std::chrono::year_month_day& from,
		const std::chrono::year_month_day& to) const;
};