#pragma once
#include <fstream>
#include <sstream>
#include "../Runtime/Component.h"
#include "../Runtime/HierachyManager.h"

class Box2dComponent : public Runtime::Component
{

//public:
//    TestComponent() : Component() {}
//    
//	//Input
//    float posX;
//    float posY;
//    bool dynamic;
//    float width;
//    float height;
//
//    void Start() {
//		//Body type
//
//		b2BodyDef myBodyDef;
//		b2Body* myBody;
//
//		CreateShape(float posX, float posY, bool dynamic, float width, float height) : Component()
//		{
//			//Body type
//			myBodyDef.type = (dynamic) ? b2_dynamicBody : b2_staticBody;
//			myBodyDef.position.Set(posX, posY);
//			myBodyDef.angle = 0
//			myBody = myWorld.CreateBody(&myBodyDef);
//
//			///Shape types
//			//Box
//			b2PolygonShape shapeBox;
//			shapeBox.SetAsBox(height, width);
//			//Circle
//			b2CircleShape shapeCircle;
//			shapeCircle.m_p.Set(0, 0);
//			shapeCircle.m_radius = width;
//
//			//Fixture
//			b2FixtureDef boxFixtureDef;
//			if (height == 0) boxFixtureDef.shape = &shapeCircle;
//			else boxFixtureDef.shape = &shapeBox;
//			boxFixtureDef.density = 1;
//			myBody->CreateFixture(&boxFixtureDef);
//		}
//
//		virtual void Start() override; 
//		virtual void Update() override; 
//
//	private:
//		
};
