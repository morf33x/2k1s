#include "Vegetable.h"
#include <cmath>
#include <stdexcept>

std::string Vegetable::formatNumber(const double value)
{
	const long long scaled = static_cast<long long>(std::llround(value * 100.0));
	const long long absScaled = scaled < 0 ? -scaled : scaled;
	const long long whole = absScaled / 100;
	const long long frac = absScaled % 100;

	std::string result = (scaled < 0 ? "-" : "") + std::to_string(whole) + ".";
	if (frac < 10)
	{
		result += "0";
	}
	result += std::to_string(frac);
	return result;
}

std::string Vegetable::formatDate(const std::chrono::year_month_day& date)
{
	const unsigned d = static_cast<unsigned>(date.day());
	const unsigned m = static_cast<unsigned>(date.month());
	const int y = static_cast<int>(date.year());

	return (d < 10 ? "0" : "") + std::to_string(d) + "."
		+ (m < 10 ? "0" : "") + std::to_string(m) + "."
		+ std::to_string(y);
}

Vegetable::Vegetable(
	const std::string& name,
	const double purchasePrice,
	const double salePrice,
	const double totalQuantity,
	const double spoiledQuantity,
	const std::chrono::year_month_day& arrivalDate)
	: name(name)
	, purchasePrice(purchasePrice)
	, salePrice(salePrice)
	, totalQuantity(totalQuantity)
	, spoiledQuantity(spoiledQuantity)
	, soldQuantity(0.0)
	, arrivalDate(arrivalDate)
{
	if (name.empty())
	{
		throw std::invalid_argument("Название товара не может быть пустым");
	}
	if (purchasePrice < 0.0 || salePrice < 0.0)
	{
		throw std::invalid_argument("Цена не может быть отрицательной");
	}
	if (totalQuantity <= 0.0)
	{
		throw std::invalid_argument("Общее количество товара должно быть больше нуля");
	}
	if (spoiledQuantity < 0.0 || spoiledQuantity > totalQuantity)
	{
		throw std::invalid_argument("Количество испорченного товара вне допустимого диапазона");
	}
	if (!arrivalDate.ok())
	{
		throw std::invalid_argument("Некорректная дата поступления");
	}
}

std::string Vegetable::toString() const
{
	return "[" + getCategory() + "] " + name
		+ " | Поступление: " + formatDate(arrivalDate)
		+ " | Закупка: " + formatNumber(purchasePrice) + " руб."
		+ " | Продажа: " + formatNumber(salePrice) + " руб."
		+ " | Всего: " + formatNumber(totalQuantity) + " " + getUnit()
		+ " | Испорчено: " + formatNumber(spoiledQuantity) + " " + getUnit()
		+ " | Доступно: " + formatNumber(getAvailableQuantity()) + " " + getUnit()
		+ " | Фасовка: " + getPackagingInfo();
}

const std::string& Vegetable::getName() const
{
	return name;
}

double Vegetable::getPurchasePrice() const
{
	return purchasePrice;
}

double Vegetable::getSalePrice() const
{
	return salePrice;
}

double Vegetable::getTotalQuantity() const
{
	return totalQuantity;
}

double Vegetable::getSpoiledQuantity() const
{
	return spoiledQuantity;
}

double Vegetable::getSoldQuantity() const
{
	return soldQuantity;
}

double Vegetable::getGoodQuantity() const
{
	return totalQuantity - spoiledQuantity;
}

double Vegetable::getAvailableQuantity() const
{
	return totalQuantity - spoiledQuantity - soldQuantity;
}

double Vegetable::getGoodPercentage() const
{
	return (getGoodQuantity() / totalQuantity) * 100.0;
}

double Vegetable::getSpoiledPercentage() const
{
	return (spoiledQuantity / totalQuantity) * 100.0;
}

const std::chrono::year_month_day& Vegetable::getArrivalDate() const
{
	return arrivalDate;
}

void Vegetable::markSpoiled(const double amount)
{
	if (amount <= 0.0 || amount > getAvailableQuantity())
	{
		throw std::invalid_argument("Некорректное количество для списания порчи");
	}
	spoiledQuantity += amount;
}

void Vegetable::sell(const double amount)
{
	if (amount <= 0.0 || amount > getAvailableQuantity())
	{
		throw std::invalid_argument("Недостаточно доступного товара для продажи");
	}
	soldQuantity += amount;
}