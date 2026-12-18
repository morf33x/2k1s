#pragma once
#include <chrono>
#include <string>

/**
 * @brief Абстрактный базовый класс овощного товара, поступающего со склада
 */
class Vegetable
{
protected:
	/**
	 * @brief Наименование овоща
	 */
	std::string name;

	/**
	 * @brief Закупочная цена со склада за единицу товара
	 */
	double purchasePrice;

	/**
	 * @brief Розничная цена продажи за единицу товара
	 */
	double salePrice;

	/**
	 * @brief Общее количество товара, поступившего со склада
	 */
	double totalQuantity;

	/**
	 * @brief Количество испорченного товара
	 */
	double spoiledQuantity;

	/**
	 * @brief Количество проданного товара
	 */
	double soldQuantity;

	/**
	 * @brief Дата поступления и расфасовки товара
	 */
	std::chrono::year_month_day arrivalDate;

	/**
	 * @brief Отформатировать вещественное число с двумя знаками после запятой
	 * @param value Число для форматирования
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
	 * @brief Конструктор базового класса овощного товара
	 * @param name Наименование овоща
	 * @param purchasePrice Закупочная цена за единицу
	 * @param salePrice Розничная цена за единицу
	 * @param totalQuantity Общее поступившее количество
	 * @param spoiledQuantity Начальное количество испорченного товара
	 * @param arrivalDate Дата поступления со склада
	 * @throw std::invalid_argument При некорректных параметрах партии
	 */
	Vegetable(
		const std::string& name,
		const double purchasePrice,
		const double salePrice,
		const double totalQuantity,
		const double spoiledQuantity,
		const std::chrono::year_month_day& arrivalDate);

	/**
	 * @brief Виртуальный деструктор по умолчанию
	 */
	virtual ~Vegetable() = default;

	/**
	 * @brief Получить категорию товара
	 * @return Название категории
	 */
	virtual std::string getCategory() const = 0;

	/**
	 * @brief Получить описание расфасовки товара
	 * @return Строка с характеристиками расфасовки
	 */
	virtual std::string getPackagingInfo() const = 0;

	/**
	 * @brief Получить единицу измерения товара
	 * @return Единица измерения (например, «кг», «уп.», «пуч.»)
	 */
	virtual std::string getUnit() const = 0;

	/**
	 * @brief Сформировать полную строковую информацию о товаре
	 * @return Строковое представление объекта
	 */
	virtual std::string toString() const;

	/**
	 * @brief Получить наименование овоща
	 * @return Наименование
	 */
	const std::string& getName() const;

	/**
	 * @brief Получить закупочную цену
	 * @return Закупочная цена за единицу
	 */
	double getPurchasePrice() const;

	/**
	 * @brief Получить розничную цену продажи
	 * @return Цена продажи за единицу
	 */
	double getSalePrice() const;

	/**
	 * @brief Получить общее поступившее количество товара
	 * @return Общее количество
	 */
	double getTotalQuantity() const;

	/**
	 * @brief Получить количество испорченного товара
	 * @return Количество испорченного товара
	 */
	double getSpoiledQuantity() const;

	/**
	 * @brief Получить количество проданного товара
	 * @return Количество проданного товара
	 */
	double getSoldQuantity() const;

	/**
	 * @brief Получить количество хорошего (неиспорченного) товара из партии
	 * @return Количество хорошего товара
	 */
	double getGoodQuantity() const;

	/**
	 * @brief Получить текущий доступный к продаже остаток товара
	 * @return Доступный остаток
	 */
	double getAvailableQuantity() const;

	/**
	 * @brief Получить долю хорошего товара в процентах
	 * @return Процент хорошего товара (0..100)
	 */
	double getGoodPercentage() const;

	/**
	 * @brief Получить долю испорченного товара в процентах
	 * @return Процент испорченного товара (0..100)
	 */
	double getSpoiledPercentage() const;

	/**
	 * @brief Получить дату поступления партии
	 * @return Константная ссылка на дату поступления
	 */
	const std::chrono::year_month_day& getArrivalDate() const;

	/**
	 * @brief Зафиксировать порчу части оставшегося товара
	 * @param amount Количество испортившегося товара
	 * @throw std::invalid_argument Если количество <= 0 или превышает доступный остаток
	 */
	void markSpoiled(const double amount);

	/**
	 * @brief Списать часть доступного товара при продаже
	 * @param amount Продаваемое количество
	 * @throw std::invalid_argument Если количество <= 0 или превышает доступный остаток
	 */
	void sell(const double amount);
};