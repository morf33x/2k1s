#pragma once
#include "Vegetable.h"
#include <chrono>
#include <string>

/**
 * @brief Овощи, расфасованные в индивидуальные лотки или контейнеры
 */
class PackagedVegetable : public Vegetable
{
private:
	/**
	 * @brief Тип упаковки (лоток, контейнер, пакет)
	 */
	std::string containerType;

	/**
	 * @brief Срок годности после расфасовки (в днях)
	 */
	int shelfLifeDays;

public:
	/**
	 * @brief Конструктор фасованного овоща
	 * @param name Наименование овоща
	 * @param purchasePrice Закупочная цена за упаковку
	 * @param salePrice Розничная цена за упаковку
	 * @param totalQuantity Количество упаковок
	 * @param spoiledQuantity Количество испорченных упаковок
	 * @param arrivalDate Дата поступления
	 * @param containerType Тип упаковки
	 * @param shelfLifeDays Срок годности в днях
	 * @throw std::invalid_argument При пустом типе упаковки или сроке годности <= 0
	 */
	PackagedVegetable(
		const std::string& name,
		const double purchasePrice,
		const double salePrice,
		const double totalQuantity,
		const double spoiledQuantity,
		const std::chrono::year_month_day& arrivalDate,
		const std::string& containerType,
		const int shelfLifeDays);

	/**
	 * @brief Получить тип упаковки
	 * @return Название типа упаковки
	 */
	const std::string& getContainerType() const;

	/**
	 * @brief Получить срок годности в днях
	 * @return Количество дней хранения
	 */
	int getShelfLifeDays() const;

	/**
	 * @brief Получить категорию товара
	 * @return «Фасованный овощ»
	 */
	std::string getCategory() const override;

	/**
	 * @brief Получить описание расфасовки
	 * @return Информация о типе упаковки и сроке годности
	 */
	std::string getPackagingInfo() const override;

	/**
	 * @brief Получить единицу измерения
	 * @return «уп.»
	 */
	std::string getUnit() const override;
};