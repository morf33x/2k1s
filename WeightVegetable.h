#pragma once
#include "Vegetable.h"
#include <chrono>
#include <string>

/**
 * @brief Весовые овощи, расфасованные в сетки или мешки
 */
class WeightVegetable : public Vegetable
{
private:
	/**
	 * @brief Вес одной фасовочной сетки (кг)
	 */
	double bagWeightKg;

	/**
	 * @brief Сорт овоща
	 */
	std::string sort;

public:
	/**
	 * @brief Конструктор весового овоща
	 * @param name Наименование овоща
	 * @param purchasePrice Закупочная цена за кг
	 * @param salePrice Розничная цена за кг
	 * @param totalQuantity Общий вес партии (кг)
	 * @param spoiledQuantity Вес испорченного товара (кг)
	 * @param arrivalDate Дата поступления
	 * @param bagWeightKg Вес одной фасовочной сетки (кг)
	 * @param sort Сорт овоща
	 * @throw std::invalid_argument При некорректном весе сетки или пустом сорте
	 */
	WeightVegetable(
		const std::string& name,
		const double purchasePrice,
		const double salePrice,
		const double totalQuantity,
		const double spoiledQuantity,
		const std::chrono::year_month_day& arrivalDate,
		const double bagWeightKg,
		const std::string& sort);

	/**
	 * @brief Получить вес фасовочной сетки
	 * @return Вес сетки в кг
	 */
	double getBagWeightKg() const;

	/**
	 * @brief Получить сорт овоща
	 * @return Название сорта
	 */
	const std::string& getSort() const;

	/**
	 * @brief Получить категорию товара
	 * @return «Весовой овощ»
	 */
	std::string getCategory() const override;

	/**
	 * @brief Получить описание расфасовки
	 * @return Информация о сорте и весе сетки
	 */
	std::string getPackagingInfo() const override;

	/**
	 * @brief Получить единицу измерения
	 * @return «кг»
	 */
	std::string getUnit() const override;
};