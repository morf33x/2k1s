#include "WeightVegetable.h"
#include <stdexcept>

WeightVegetable::WeightVegetable(
	const std::string& name,
	const double purchasePrice,
	const double salePrice,
	const double totalQuantity,
	const double spoiledQuantity,
	const std::chrono::year_month_day& arrivalDate,
	const double bagWeightKg,
	const std::string& sort)
	: Vegetable(name, purchasePrice, salePrice, totalQuantity, spoiledQuantity, arrivalDate)
	, bagWeightKg(bagWeightKg)
	, sort(sort)
{
	if (bagWeightKg <= 0.0)
	{
		throw std::invalid_argument("Вес фасовочной сетки должен быть больше нуля");
	}
	if (sort.empty())
	{
		throw std::invalid_argument("Сорт овоща не может быть пустым");
	}
}

double WeightVegetable::getBagWeightKg() const
{
	return bagWeightKg;
}

const std::string& WeightVegetable::getSort() const
{
	return sort;
}

std::string WeightVegetable::getCategory() const
{
	return "Весовой овощ";
}

std::string WeightVegetable::getPackagingInfo() const
{
	return "сетки по " + formatNumber(bagWeightKg) + " кг, сорт «" + sort + "»";
}

std::string WeightVegetable::getUnit() const
{
	return "кг";
}