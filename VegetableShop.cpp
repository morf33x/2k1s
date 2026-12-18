#include "VegetableShop.h"
#include <algorithm>
#include <iterator>
#include <numeric>
#include <stdexcept>

void VegetableShop::addProduct(Vegetable& product)
{
	products.push_back(&product);
	operations.emplace_back(
		product.getName(),
		OperationType::Incoming,
		product.getTotalQuantity(),
		product.getPurchasePrice(),
		product.getPurchasePrice(),
		product.getArrivalDate());
}

void VegetableShop::sellProduct(
	const std::string& productName,
	const double quantity,
	const std::chrono::year_month_day& saleDate)
{
	if (productName.empty() || quantity <= 0.0)
	{
		throw std::invalid_argument("Некорректное наименование или количество товара для продажи");
	}
	if (!saleDate.ok())
	{
		throw std::invalid_argument("Некорректная дата продажи");
	}

	const double totalAvailable = std::accumulate(
		products.begin(),
		products.end(),
		0.0,
		[&](const double sum, const Vegetable* item)
		{
			if (item->getName() == productName && item->getArrivalDate() <= saleDate)
			{
				return sum + item->getAvailableQuantity();
			}
			return sum;
		});

	if (totalAvailable < quantity)
	{
		throw std::invalid_argument("Недостаточно товара в наличии на указанную дату");
	}

	double remaining = quantity;
	for (Vegetable* item : products)
	{
		if (remaining <= 0.0)
		{
			break;
		}
		if (item->getName() == productName
			&& item->getArrivalDate() <= saleDate
			&& item->getAvailableQuantity() > 0.0)
		{
			const double soldPart = std::min(remaining, item->getAvailableQuantity());
			item->sell(soldPart);
			operations.emplace_back(
				productName,
				OperationType::Sale,
				soldPart,
				item->getSalePrice(),
				item->getPurchasePrice(),
				saleDate);
			remaining -= soldPart;
		}
	}
}

std::vector<const Vegetable*> VegetableShop::getAllProducts() const
{
	return std::vector<const Vegetable*>(products.begin(), products.end());
}

std::vector<const Vegetable*> VegetableShop::getAssortmentOnDate(const std::chrono::year_month_day& date) const
{
	if (!date.ok())
	{
		throw std::invalid_argument("Некорректная дата");
	}

	std::vector<const Vegetable*> result;
	std::copy_if(
		products.begin(),
		products.end(),
		std::back_inserter(result),
		[&](const Vegetable* item)
		{
			return item->getArrivalDate() <= date && item->getAvailableQuantity() > 0.0;
		});
	return result;
}

std::vector<StockOperation> VegetableShop::getProductFlow(const std::string& productName) const
{
	std::vector<StockOperation> result;
	std::copy_if(
		operations.begin(),
		operations.end(),
		std::back_inserter(result),
		[&](const StockOperation& op)
		{
			return op.getProductName() == productName;
		});
	return result;
}

double VegetableShop::getTotalIncoming(const std::string& productName) const
{
	return std::accumulate(
		operations.begin(),
		operations.end(),
		0.0,
		[&](const double sum, const StockOperation& op)
		{
			if (op.getProductName() == productName && op.getType() == OperationType::Incoming)
			{
				return sum + op.getQuantity();
			}
			return sum;
		});
}

double VegetableShop::getTotalOutgoing(const std::string& productName) const
{
	return std::accumulate(
		operations.begin(),
		operations.end(),
		0.0,
		[&](const double sum, const StockOperation& op)
		{
			if (op.getProductName() == productName && op.getType() == OperationType::Sale)
			{
				return sum + op.getQuantity();
			}
			return sum;
		});
}

double VegetableShop::calculateProfit(
	const std::string& productName,
	const std::chrono::year_month_day& from,
	const std::chrono::year_month_day& to) const
{
	if (!from.ok() || !to.ok())
	{
		throw std::invalid_argument("Некорректная дата отчетного периода");
	}
	if (from > to)
	{
		throw std::invalid_argument("Начальная дата периода не может быть позже конечной");
	}

	return std::accumulate(
		operations.begin(),
		operations.end(),
		0.0,
		[&](const double sum, const StockOperation& op)
		{
			if (op.getProductName() == productName
				&& op.getType() == OperationType::Sale
				&& op.getDate() >= from
				&& op.getDate() <= to)
			{
				return sum + (op.getUnitPrice() - op.getUnitCost()) * op.getQuantity();
			}
			return sum;
		});
}

std::pair<double, double> VegetableShop::getQualityRatio(const std::string& productName) const
{
	const double totalQty = std::accumulate(
		products.begin(),
		products.end(),
		0.0,
		[&](const double sum, const Vegetable* item)
		{
			return item->getName() == productName ? sum + item->getTotalQuantity() : sum;
		});

	if (totalQty <= 0.0)
	{
		throw std::invalid_argument("Товар с указанным наименованием не найден");
	}

	const double spoiledQty = std::accumulate(
		products.begin(),
		products.end(),
		0.0,
		[&](const double sum, const Vegetable* item)
		{
			return item->getName() == productName ? sum + item->getSpoiledQuantity() : sum;
		});

	const double spoiledPercent = (spoiledQty / totalQty) * 100.0;
	const double goodPercent = ((totalQty - spoiledQty) / totalQty) * 100.0;
	return { goodPercent, spoiledPercent };
}

double VegetableShop::getSoldQuantity(
	const std::string& productName,
	const std::chrono::year_month_day& from,
	const std::chrono::year_month_day& to) const
{
	if (!from.ok() || !to.ok())
	{
		throw std::invalid_argument("Некорректная дата отчетного периода");
	}
	if (from > to)
	{
		throw std::invalid_argument("Начальная дата периода не может быть позже конечной");
	}

	return std::accumulate(
		operations.begin(),
		operations.end(),
		0.0,
		[&](const double sum, const StockOperation& op)
		{
			if (op.getProductName() == productName
				&& op.getType() == OperationType::Sale
				&& op.getDate() >= from
				&& op.getDate() <= to)
			{
				return sum + op.getQuantity();
			}
			return sum;
		});
}