#include "PackagedVegetable.h"
#include <stdexcept>

PackagedVegetable::PackagedVegetable(
	const std::string& name,
	const double purchasePrice,
	const double salePrice,
	const double totalQuantity,
	const double spoiledQuantity,
	const std::chrono::year_month_day& arrivalDate,
	const std::string& containerType,
	const int shelfLifeDays)
	: Vegetable(name, purchasePrice, salePrice, totalQuantity, spoiledQuantity, arrivalDate)
	, containerType(containerType)
	, shelfLifeDays(shelfLifeDays)
{
	if (containerType.empty())
	{
		throw std::invalid_argument("Тип упаковки не может быть пустым");
	}
	if (shelfLifeDays <= 0)
	{
		throw std::invalid_argument("Срок годности должен быть больше нуля");
	}
}

const std::string& PackagedVegetable::getContainerType() const
{
	return containerType;
}

int PackagedVegetable::getShelfLifeDays() const
{
	return shelfLifeDays;
}

std::string PackagedVegetable::getCategory() const
{
	return "Фасованный овощ";
}

std::string PackagedVegetable::getPackagingInfo() const
{
	return containerType + ", срок годности " + std::to_string(shelfLifeDays) + " дн.";
}

std::string PackagedVegetable::getUnit() const
{
	return "уп.";
}