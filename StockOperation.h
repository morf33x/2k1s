#pragma once
#include <chrono>
#include <string>

/**
 * @brief Тип складской операции (приход со склада или продажа)
 */
enum class OperationType
{
	Incoming,
	Sale
};

/**
 * @brief Запись о движении товара (приходе или расходе)
 */
class StockOperation
{
private:
	/**
	 * @brief Наименование товара
	 */
	std::string productName;

	/**
	 * @brief Тип операции
	 */
	OperationType type;

	/**
	 * @brief Количество товара в операции
	 */
	double quantity;

	/**
	 * @brief Цена за единицу в операции (закупочная для прихода, розничная для продажи)
	 */
	double unitPrice;

	/**
	 * @brief Закупочная себестоимость единицы товара
	 */
	double unitCost;

	/**
	 * @brief Дата проведения операции
	 */
	std::chrono::year_month_day date;

	/**
	 * @brief Отформатировать число с двумя знаками после запятой
	 * @param value Число
	 * @return Отформатированная строка
	 */
	static std::string formatNumber(const double value);

	/**
	 * @brief Отформатировать дату в строку формата DD.MM.YYYY
	 * @param date Календарная дата
	 * @return Строковое представление даты
	 */
	static std::string formatDate(const std::chrono::year_month_day& date);

public:
	/**
	 * @brief Конструктор записи движения товара
	 * @param productName Наименование товара
	 * @param type Тип операции (Incoming или Sale)
	 * @param quantity Количество товара
	 * @param unitPrice Цена за единицу
	 * @param unitCost Себестоимость единицы
	 * @param date Дата операции
	 * @throw std::invalid_argument При некорректных параметрах операции
	 */
	StockOperation(
		const std::string& productName,
		const OperationType type,
		const double quantity,
		const double unitPrice,
		const double unitCost,
		const std::chrono::year_month_day& date);

	/**
	 * @brief Получить наименование товара
	 * @return Наименование товара
	 */
	const std::string& getProductName() const;

	/**
	 * @brief Получить тип операции
	 * @return Тип операции
	 */
	OperationType getType() const;

	/**
	 * @brief Получить количество товара
	 * @return Количество
	 */
	double getQuantity() const;

	/**
	 * @brief Получить цену за единицу в операции
	 * @return Цена за единицу
	 */
	double getUnitPrice() const;

	/**
	 * @brief Получить себестоимость единицы товара
	 * @return Себестоимость
	 */
	double getUnitCost() const;

	/**
	 * @brief Получить дату операции
	 * @return Константная ссылка на дату
	 */
	const std::chrono::year_month_day& getDate() const;

	/**
	 * @brief Преобразовать операцию в строковое описание
	 * @return Строковое представление записи прихода/расхода
	 */
	std::string toString() const;
};