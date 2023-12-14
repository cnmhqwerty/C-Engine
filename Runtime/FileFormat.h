#pragma once

#include "EngineRuntime.h"
#include "ComponentLibrary.h"
#include "Tokenizer.h"
#include "HierachyManager.h"
#include "Scripting.h"

namespace Runtime {
	struct FileFormat {
#pragma region Serialisation
		static void SerializeGameObject(std::ofstream& file, GameObject* object) {
			// Serialise object & components

			file << "\n#1: GameObject" << std::endl;
			file << " Name\t\t> " << object->name << std::endl;
			file << " FileID\t\t> " << object->GetID() << std::endl;
			// Check tag
			//if (object->tag == "") { object->tag = "None"; }
			file << " Tag\t\t> " << object->m_tag->GetTagID() << std::endl;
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
					SerializeSpriteRendererComponent(file, component);
				}
				else if (dynamic_cast<Physics::Box2dComponent*>(component) != nullptr) {
					SerializeColliderComponent(file, component);
				}
				else if (dynamic_cast<Audio::EffectComponent*>(component) != nullptr) {
					SerializeEffectComponent(file, component);
				}
				else if (dynamic_cast<Audio::MusicComponent*>(component) != nullptr) {
					SerializeMusicComponent(file, component);
				}
				else if (dynamic_cast<UI::TextComponent*>(component) != nullptr) {
					SerializeUIComponent(file, component);
				}
				else if (dynamic_cast<Scripting::ScriptComponent*>(component) != nullptr) {
					SerializeScriptComponent(file, component);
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

		static void SerializeSpriteRendererComponent(std::ofstream& file, Component* component) {
			// Create sprite renderer component to text format
			Graphics::SpriteRenderComponent* spriteRenderCom = (Graphics::SpriteRenderComponent*)component;
			file << "\n#3: Sprite Renderer Component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "Width\t\t> " << spriteRenderCom->w << std::endl;
			file << "Height\t\t> " << spriteRenderCom->h << std::endl;
			file << "Texture Path\t> " << spriteRenderCom->GetTextureName() << std::endl;
		}

		static void SerializeColliderComponent(std::ofstream& file, Component* component) {
			Physics::Box2dComponent* box2dComponent = (Physics::Box2dComponent*)component;
			file << "\n#5: Collider Component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "PosX\t" << box2dComponent->posX << std::endl;
			file << "PosY\t" << box2dComponent->posY << std::endl;
			file << "Dynamic\t" << box2dComponent->dynamic << std::endl;
			file << "Width\t" << box2dComponent->width<<std::endl;
			file << "Height\t" << box2dComponent->height << std::endl;
		}

		static void SerializeEffectComponent(std::ofstream& file, Component* component) {
			Audio::EffectComponent* effectComponent = (Audio::EffectComponent*)component;
			file << "\n#8: Effect component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "Loop\t" << effectComponent->GetLoop() << std::endl;
			file << "delay\t" << effectComponent->GetDelayed() << std::endl;
			file << "isdelayed\t" << effectComponent->GetIsDelayed() << std::endl;
		}

		static void SerializeMusicComponent(std::ofstream& file, Component* component) {
			Audio::MusicComponent* musicComponent = (Audio::MusicComponent*)component;
			file << "\n#7: Music Component" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "Play On Awake\t" << musicComponent->GetPlayOnAwake() << std::endl;
			file << "Delay\t" << musicComponent->GetDelayed() << std::endl;
			file << "Is Delayed\t" << musicComponent->GetIsDelayed() << std::endl;
		}

		static void SerializeUIComponent(std::ofstream& file, Component* component) {
			UI::TextComponent* UIComponent = (UI::TextComponent*)component;
			//UI::UITextComponent* UIComponent = (UI::UITextComponent*)component;
			file << "\n#9: UITextComponent" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "Font Size\t> " << UIComponent->GetTextSize() << std::endl;
			file << "Font Style\t> " << UIComponent->GetFontStyle() << std::endl;
			file << "Font Name\t> " << UIComponent->GetFontName() << std::endl;
			file << "Position X\t> " << UIComponent->m_xPos << std::endl;
			file << "Position Y\t> " << UIComponent->m_yPos << std::endl;
			file << "Width\t\t> " << UIComponent->m_width << std::endl;
			file << "Height\t\t> " << UIComponent->m_height << std::endl;
			file << "Text Data\t> " << UIComponent->GetTextData() << std::endl;
		}

		static void SerializeScriptComponent(std::ofstream& file, Component* component) {
			Scripting::ScriptComponent* ScriptComponent = (Scripting::ScriptComponent*)component;
			file << "\n#6: ScriptComponent" << std::endl;
			file << "Parent ID\t> " << component->GetOwnerID() << std::endl;
			file << "FilePath\t> " << ScriptComponent->GetFilePath() << std::endl;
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
					ReadColliderComponent(objectManager);
					break;
				case 6:	// Script Component
					
					break;
				case 7: // Music Component
					ReadMusicComponent(objectManager);
					break;
				case 8: // Sound Effect Component
					ReadEffectComponent(objectManager);
					break;
				case 9: //UI Component 
					ReadUIComponent(objectManager);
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

			// Get tag from tag manager
			uint32_t tagID = Tokenizer::NextTokenInt();
			

			uint32_t parentID = Tokenizer::NextTokenInt();
			// Check whether object has a parent
			if (parentID > 0) {
				// Add object to existing object
				GameObject* parentObj = objectManager->FindObjectByID(objectManager->GetObjects(), parentID);
				if (parentObj != nullptr) {
					parentObj->SetChild(objectManager->CreateObject(objName, id, Runtime::EngineRuntime::GetTagManager()->FindTagByID(tagID), parentID));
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
					Runtime::EngineRuntime::GetTagManager()->FindTagByID(tagID),		// Tag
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
			if (spriteRendererComponent == nullptr) { 
				// Add new component to object
				spriteRendererComponent = new Graphics::SpriteRenderComponent(ownerID);
			}
			spriteRendererComponent->w = Tokenizer::NextTokenFloat();
			spriteRendererComponent->h = Tokenizer::NextTokenFloat();
			spriteRendererComponent->SetTextureName(Tokenizer::NextTokenString());
			// Assign other variables
			spriteRendererComponent->SetRenderer(EngineRuntime::GetGraphics()->GetRenderer());
			spriteRendererComponent->SetTexture();
			// Add component to object
			ownerObj->AddComponent(spriteRendererComponent);
		}
		static void ReadColliderComponent(HierachyManager* objectManager) {
			// Create a box2d renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Physics::Box2dComponent* box2dComponent = dynamic_cast<Physics::Box2dComponent*>(ownerObj->GetComponent<Physics::Box2dComponent>());
			// Change component values on owner object
			if (box2dComponent == nullptr) {
				box2dComponent = new Physics::Box2dComponent(ownerObj->GetID());
			} // Prevent error - encase object somehow has no transform
			box2dComponent->posX = Tokenizer::NextTokenFloat();
			box2dComponent->posY = Tokenizer::NextTokenFloat();
			box2dComponent->dynamic = Tokenizer::NextTokenBool();
			box2dComponent->width = Tokenizer::NextTokenFloat();
			box2dComponent->height = Tokenizer::NextTokenFloat();
			// Add component to object
			ownerObj->AddComponent(box2dComponent);
		}
		static void ReadEffectComponent(HierachyManager* objectManager) {
		//create a effect renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Audio::EffectComponent* effectComponent = dynamic_cast<Audio::EffectComponent*>(ownerObj->GetComponent<Audio::EffectComponent>());
			// Change component values on owner object
			if (effectComponent == nullptr) { 
				effectComponent = new Audio::EffectComponent(SoundManager::Instance(), ownerObj->GetID());
			}//Prevent error - encase object somehow has no transform
			effectComponent->SetLoop(Tokenizer::NextTokenBool());
			effectComponent->SetDelayed(Tokenizer::NextTokenFloat());
			effectComponent->SetIsDelayed(Tokenizer::NextTokenBool());
			// Add component to object
			ownerObj->AddComponent(effectComponent);
		}
		static void ReadMusicComponent(HierachyManager* objectManager) {
			//create a music renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Audio::MusicComponent* musicComponent = dynamic_cast<Audio::MusicComponent*>(ownerObj->GetComponent<Audio::MusicComponent>());
			//change component values on owner object
			if (musicComponent == nullptr) { 
				musicComponent = new Audio::MusicComponent(SoundManager::Instance(), ownerObj->GetID());
			}
			musicComponent->SetPlayOnAwake(Tokenizer::NextTokenBool());
			musicComponent->SetDelayed(Tokenizer::NextTokenFloat());
			musicComponent->SetIsDelayed(Tokenizer::NextTokenBool());
			// Add component to object
			ownerObj->AddComponent(musicComponent);
		}
		static void ReadUIComponent(HierachyManager* objectManager) {
			//create a UI renderer component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			UI::TextComponent* uiComponent = dynamic_cast<UI::TextComponent*>(ownerObj->GetComponent<UI::TextComponent>());
			//change component values on owner objects 
			if (uiComponent == nullptr) { 
				uiComponent = new UI::TextComponent(ownerObj->GetID()); 
			}
			uiComponent->SetTextSize(Tokenizer::NextTokenInt());
			uiComponent->SetFontStyle(Tokenizer::NextTokenInt());
			uiComponent->SetFontName(Tokenizer::NextTokenString());
			uiComponent->m_xPos = Tokenizer::NextTokenInt();
			uiComponent->m_yPos = Tokenizer::NextTokenInt();
			uiComponent->m_width = Tokenizer::NextTokenInt();
			uiComponent->m_height = Tokenizer::NextTokenInt();
			uiComponent->SetText(Tokenizer::NextTokenString());
			// Add component to object
			ownerObj->AddComponent(uiComponent);
		}
		static void ReadScriptComponent(HierachyManager* objectManager) {
			//create a script render component
			int ownerID = Tokenizer::NextTokenInt();
			GameObject* ownerObj = objectManager->FindObjectByID(objectManager->GetObjects(), ownerID);
			Scripting::ScriptComponent* scriptComponent = dynamic_cast<Scripting::ScriptComponent*>(ownerObj->GetComponent<Scripting::ScriptComponent>());
			//change component value on owner objects
			if (scriptComponent == nullptr) { return; }
			scriptComponent->SetFilePath(Tokenizer::NextTokenString());
			// Add component to object
			ownerObj->AddComponent(scriptComponent);
		}

	#pragma endregion
#pragma endregion
	};
}