#pragma once

#include "EngineRuntime.h"
#include "ComponentLibrary.h"
#include "Tokenizer.h"
#include "HierachyManager.h"

namespace Runtime {
	struct FileFormat {
#pragma region Serialisation
		static void SerializeGameObject(std::ofstream& file, GameObject* object) {
			// Serialise object & components

			file << "\n#1: GameObject" << std::endl;
			file << " Name\t\t> " << object->name << std::endl;
			file << " FileID\t\t> " << object->GetID() << std::endl;
			// Check tag
			if (object->tag == "") { object->tag = "None"; }
			file << " Tag\t\t> " << object->tag << std::endl;
			// Check parent
			if (object->GetParent() == nullptr) {
				file << " ParentID\t> 0" << std::endl;
			}
			else {
				file << " ParentID\t> " << object->GetParent()->GetID() << std::endl;
			}

			// Loop Objects Components
			for (int i = 0; i < object->GetComponents().size(); i++) {
				Component* component = object->GetComponents()[i];
				if (dynamic_cast<TransformComponent*>(component) != nullptr) {
					SerializeTransformComponent(file, component);
				}
				else if (dynamic_cast<Graphics::SpriteRenderComponent*>(component) != nullptr) {
					SerializeTransformComponent(file, component);
				}
			}
		}
	#pragma region Serialize Components
	private:
		static void SerializeTransformComponent(std::ofstream& file, Component* component) {
			// Create a transform component to text
			TransformComponent* transformCom = (TransformComponent*)component;
			file << "\n#2: Transform Component" << std::endl;
			file << " Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << " Position X\t> " << transformCom->m_xPos << std::endl;
			file << " Position Y\t> " << transformCom->m_yPos << std::endl;
			file << " Scale X\t> " << transformCom->m_xScale << std::endl;
			file << " Scale Y\t> " << transformCom->m_yScale << std::endl;
			file << " Rotation\t> " << transformCom->m_rotation << std::endl;
		}
		static void SerializeSpriteRenderer(std::ofstream& file, Component* component) {
			// Create sprite renderer component to text format
			Graphics::SpriteRenderComponent* spriteRenderCom = (Graphics::SpriteRenderComponent*)component;
			file << "\n#3: Sprite Renderer Component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "Width\t> " << spriteRenderCom->w << std::endl;
			file << "Height\t> " << spriteRenderCom->h << std::endl;
			file << "Texture Name\t> " << spriteRenderCom->TextureName << std::endl;
		}

		static void SerializeColliderComponent(std::ofstream& file, Component* component) {
			Physics::Box2dComponent* box2dcomponent = (Physics::Box2dComponent*)component;
			file << "\n#5: Collider Component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "PosX\t" << box2dcomponent->posX << std::endl;
			file << "PosY\t" << box2dcomponent->posY << std::endl;
			file << "Dynamic\t" << box2dcomponent->dynamic << std::endl;
			file << "Width\t" << box2dcomponent->width<<std::endl;
			file << "Height\t" << box2dcomponent->height << std::endl;
	

		}
		static void SerializeEffectComponent(std::ofstream& file, Component* component) {
			Audio::EffectComponent* effectcomponent = (Audio::EffectComponent*)component;
			file << "\n#8: Effect component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "Loop\t" << effectcomponent->GetLoop() << std::endl;
			file << "delay\t" << effectcomponent->GetDelayed() << std::endl;
			file << "isdelayed\t" << effectcomponent->GetIsDelayed() << std::endl;
		}

		static void SerializeMusicComponent(std::ofstream& file, Component* component) {
			Audio::MusicComponent* musiccomponent = (Audio::MusicComponent*)component;
			file << "\n#7: Music Component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "playonawake\t" << musiccomponent->GetPlayOnAwake() << std::endl;
			file << "delay\t" << musiccomponent->GetDelayed() << std::endl;
			file << "isdelayed\t" << musiccomponent->GetIsDelayed() << std::endl;
		}

	#pragma endregion
#pragma endregion

#pragma region Deserialisation
	public:
		static void DeserializeType(HierachyManager* objectManager) {
			// Set iterator to first element
			Tokenizer::ResetTokenIterator();
			if (*Tokenizer::m_tokenIt == string(1, Tokenizer::m_delimiters[1]))	// # Delimiter
			{
				// Find type and create object
				int type = Tokenizer::GetTokenInt();
				switch (type) {
				case 1:	// GameObject
					ReadGameObject(objectManager);
					break;
				case 2:	// Transform Component
					ReadTransformComponent(objectManager);
					break;
				case 3:	// Sprite Renderer Component
					ReadSpriteRendererComponent(objectManager);
					break;
				case 4:	// Rigidbody Component
					break;
				case 5:	// Collider Component
					break;
				case 6:	// Script Component
					break;
				case 7: // Music Component
					break;
				case 8: // Sound Effect Component
					break;
				}
			}
		}

		static bool IsNewObjectType(char i) {
			// Return true if current char is '#' delimiter
			return i == Tokenizer::m_delimiters[1];
		}

		static bool IsStartOfFile(char i) {
			// Return true if current char is '@' delimiter
			return i == Tokenizer::m_delimiters[0];
		}

	private:
		static void ReadGameObject(HierachyManager* objectManager) {
			// Create GameObject
			string objName = Tokenizer::NextTokenString();
			uint32_t id = Tokenizer::NextTokenInt();
			string tag = Tokenizer::NextTokenString();
			uint32_t parentID = Tokenizer::NextTokenInt();
			// Check whether object has a parent
			if (parentID > 0) {
				// Add object to existing object
				GameObject* parentObj = objectManager->FindObjectByID(objectManager->GetObjects(), parentID);
				if (parentObj != nullptr) {
					parentObj->SetChild(objectManager->CreateObject(objName, id, tag, parentID));
				}
				else {
					std::cout << "ERROR: Parent with ID - " << parentID << ". Does not exist in hierarchy!";
				}
			}
			else {
				// Add object to hierarchy
				objectManager->AddObject(
					objName,	// Name
					id,			// ID
					tag,		// Tag
					parentID	// Parent ID
				);
			}
		}
	#pragma region Deserialize Components
		static void ReadTransformComponent(HierachyManager* objectManager) {
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			// Change transform component values on owner object
			TransformComponent* transformComponent = dynamic_cast<TransformComponent*>(ownerObj->GetComponent<TransformComponent>());
			if (transformComponent == nullptr) { return; } // Prevent error - encase object somehow has no transform
			transformComponent->m_xPos = Tokenizer::NextTokenFloat();
			transformComponent->m_yPos = Tokenizer::NextTokenFloat();
			transformComponent->m_xScale = Tokenizer::NextTokenFloat();
			transformComponent->m_yScale = Tokenizer::NextTokenFloat();
			transformComponent->m_rotation = Tokenizer::NextTokenFloat();
		}
		static void ReadSpriteRendererComponent(HierachyManager* objectManager) {
			// Create a sprite renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Graphics::SpriteRenderComponent* spriteRendererComponent = dynamic_cast<Graphics::SpriteRenderComponent*>(ownerObj->GetComponent<Graphics::SpriteRenderComponent>());
			// Change transform component values on owner object
			if (spriteRendererComponent == nullptr) { return; }
			spriteRendererComponent->w = Tokenizer::NextTokenFloat();
			spriteRendererComponent->h = Tokenizer::NextTokenFloat();
			spriteRendererComponent->TextureName = Tokenizer::NextTokenString();
			// Assign other variables
			spriteRendererComponent->SetRenderer(EngineRuntime::GetGraphics()->GetRenderer());
			spriteRendererComponent->SetTexture();
		}
		static void ReadColliderComponent(HierachyManager* objectManager) {
			// Create a sprite renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Physics::Box2dComponent* box2dcomponent = dynamic_cast<Physics::Box2dComponent*>(ownerObj->GetComponent<Physics::Box2dComponent>());
			// Change transform component values on owner object
			if (box2dcomponent == nullptr) { return; } // Prevent error - encase object somehow has no transform
			box2dcomponent->posX = Tokenizer::NextTokenFloat();
			box2dcomponent->posY = Tokenizer::NextTokenFloat();
			box2dcomponent->dynamic = Tokenizer::NextTokenBool();
			box2dcomponent->width = Tokenizer::NextTokenFloat();
			box2dcomponent->height = Tokenizer::NextTokenFloat();
		}
		static void ReadEffectComponent(HierachyManager* objectManager) {
		//create  a sprite renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Audio::EffectComponent* effectcomponent = dynamic_cast<Audio::EffectComponent*>(ownerObj->GetComponent<Audio::EffectComponent>());
			// Change transform component values on owner object
			if (effectcomponent == nullptr) { return; }//Prevent error - encase object somehow has no transform
			effectcomponent->SetLoop(Tokenizer::NextTokenBool());
			effectcomponent->SetDelayed(Tokenizer::NextTokenFloat());
			effectcomponent->SetIsDelayed(Tokenizer::NextTokenBool());
		}
		static void ReadMusicComponent(HierachyManager* objectManager) {

			//create a sprite renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Audio::MusicComponent* musiccomponent = dynamic_cast<Audio::MusicComponent*>(ownerObj->GetComponent<Audio::MusicComponent>());
			//change transform component values on owner object
			if (musiccomponent == nullptr) { return; }
			musiccomponent->SetPlayOnAwake(Tokenizer::NextTokenBool());
			musiccomponent->SetDelayed(Tokenizer::NextTokenFloat());
			musiccomponent->SetIsDelayed(Tokenizer::NextTokenBool());
		}
	#pragma endregion
#pragma endregion
	};
}