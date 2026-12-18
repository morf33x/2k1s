#pragma once
#include "Vegetable.h"
#include <chrono>
#include <string>

/**
 * @brief Свежая зелень, расфасованная в пучки
 */
class GreensVegetable : public Vegetable
{
private:
	/**
	 * @brief Вес одного пучка в граммах
	 */
	int bunchWeightGrams;

	/**
	 * @brief Требуется ли хранение в холодильной витрине
	 */
	bool requiresRefrigeration;

public:
	/**
	 * @brief Конструктор свежей зелени
	 * @param name Наименование зелени
	 * @param purchasePrice Закупочная цена за пучок
	 * @param salePrice Розничная цена за пучок
	 * @param totalQuantity Количество пучков
	 * @param spoiledQuantity Количество испорченных пучков
	 * @param arrivalDate Дата поступления
	 * @param bunchWeightGrams Вес одного пучка (г)
	 * @param requiresRefrigeration Признак хранения в холодильнике
	 * @throw std::invalid_argument Если вес пучка <= 0
	 */
	GreensVegetable(
		const std::string& name,
		const double purchasePrice,
		const double salePrice,
		const double totalQuantity,
		const double spoiledQuantity,
		const std::chrono::year_month_day& arrivalDate,
		const int bunchWeightGrams,
		const bool requiresRefrigeration);

	/**
	 * @brief Получить вес одного пучка
	 * @return Вес в граммах
	 */
	int getBunchWeightGrams() const;

	/**
	 * @brief Проверить требование хранения в холодильнике
	 * @return true, если требуется холодильник
	 */
	bool isRefrigerationRequired() const;

	/**
	 * @brief Получить категорию товара
	 * @return «Свежая зелень»
	 */
	std::string getCategory() const override;

	/**
	 * @brief Получить описание расфасовки
	 * @return Информация о весе пучка и условиях хранения
	 */
	std::string getPackagingInfo() const override;

	/**
	 * @brief Получить единицу измерения
	 * @return «пуч.»
	 */
	std::string getUnit() const override;
};