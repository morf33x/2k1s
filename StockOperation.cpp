#include "StockOperation.h"
#include <cmath>
#include <stdexcept>

std::string StockOperation::formatNumber(const double value)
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

std::string StockOperation::formatDate(const std::chrono::year_month_day& date)
{
	const unsigned d = static_cast<unsigned>(date.day());
	const unsigned m = static_cast<unsigned>(date.month());
	const int y = static_cast<int>(date.year());

	return (d < 10 ? "0" : "") + std::to_string(d) + "."
		+ (m < 10 ? "0" : "") + std::to_string(m) + "."
		+ std::to_string(y);
}

StockOperation::StockOperation(
	const std::string& productName,
	const OperationType type,
	const double quantity,
	const double unitPrice,
	const double unitCost,
	const std::chrono::year_month_day& date)
	: productName(productName)
	, type(type)
	, quantity(quantity)
	, unitPrice(unitPrice)
	, unitCost(unitCost)
	, date(date)
{
	if (productName.empty())
	{
		throw std::invalid_argument("Название товара в операции не может быть пустым");
	}
	if (quantity <= 0.0)
	{
		throw std::invalid_argument("Количество в операции должно быть больше нуля");
	}
	if (unitPrice < 0.0 || unitCost < 0.0)
	{
		throw std::invalid_argument("Цена и себестоимость не могут быть отрицательными");
	}
	if (!date.ok())
	{
		throw std::invalid_argument("Некорректная дата операции");
	}
}

const std::string& StockOperation::getProductName() const
{
	return productName;
}

OperationType StockOperation::getType() const
{
	return type;
}

double StockOperation::getQuantity() const
{
	return quantity;
}

double StockOperation::getUnitPrice() const
{
	return unitPrice;
}

double StockOperation::getUnitCost() const
{
	return unitCost;
}

const std::chrono::year_month_day& StockOperation::getDate() const
{
	return date;
}

std::string StockOperation::toString() const
{
	const std::string typeText = (type == OperationType::Incoming) ? "Приход" : "Расход (продажа)";
	return formatDate(date) + " | " + typeText
		+ " | " + productName
		+ " | Кол-во: " + formatNumber(quantity)
		+ " | Цена: " + formatNumber(unitPrice) + " руб."
		+ " | Сумма: " + formatNumber(quantity * unitPrice) + " руб.";
}