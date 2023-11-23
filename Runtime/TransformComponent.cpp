#include "stdafx.h"
#include "ComponentLibrary.h"

Runtime::TransformComponent::~TransformComponent()
{

}

void Runtime::TransformComponent::Start()
{

}

void Runtime::TransformComponent::Update()
{

}

Runtime::Component* Runtime::TransformComponent::DuplicateComponent(uint32_t newID)
{
	Component* newComp = new TransformComponent(newID, xPos, yPos, xScale, yScale, rotation);
	return newComp;
}
