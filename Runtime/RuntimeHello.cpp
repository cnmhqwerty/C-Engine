#include "stdafx.h"
#include <iostream>
#include <thread>

#include "EventQueue.h"
#include "EventHandler.h"
#include "Event.h"
#include "GameLoop.h"

#include "Serializer.h"

#include <codecvt>

// placeholder file with a single function which says hello

namespace Runtime
{
	void RuntimeHello()
	{

		//// Serialisation
		//HierachyManager* myHierarchy = new HierachyManager();
		//myHierarchy->AddObject("Object1");
		//myHierarchy->AddObject("Object2");
		//myHierarchy->AddObject("Object3");

		//string serialiseFile = "Project999.txt";

		//Serializer::SerializeHierarchy(myHierarchy, serialiseFile);

		//return;

		return;
		// Deserialisation
		HierachyManager* testH = new HierachyManager();
		wstring testFileName = std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes("Project999.txt");
		//string testFileName = "Project999.txt";
		*testH = Serializer::DeserializeFile(testFileName);

		//TransformComponent* t = dynamic_cast<TransformComponent*>(testH->GetObjects()[0]->GetComponents()[0]);
		//std::cout << "\nx = " << t->xPos << "\ny = " << t->yPos << std::endl;

		testH->AddObject("testObject");

		return;


		#pragma region Event System

		// Create event queue
		EventQueue* eventQueue = new EventQueue();

		eventQueue->CreateMouseUpEvent(14, 53, 3287190);

		eventQueue->ReadEvent();

		#pragma endregion

		#pragma region Game Loop

		//GameLoop* gameLoop = new GameLoop();
		//gameLoop->RunLoop();


		//bool isGameRunning = true;
		//// Starts game loop in  separate thread
		//std::thread gameThread(GameLoop);

		//// Waits for user input to exit game
		//std::cout << "Press Enter to exit the game..." << std::endl;
		//std::cin.get();

		//// Set  to exit the game loop
		//isGameRunning = false;

		// Join the game loop thread to ensure it has finished
		//gameThread.join();
		#pragma endregion
	}
}
