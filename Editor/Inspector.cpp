#include "Inspector.h"
#include "Hierarchy.h"
#include "Editor.h"
#include "../Runtime/GameObject.h"
#include "../Scripting/Scripting.h"
#include "../Runtime/EngineRuntime.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <EditorUtil.h>
#include <EditVariables.h>
#include <TextComponent.h>
//#include <PhysicsWorld.cpp>
//#include <Physics.h>


using namespace Editor;
Runtime::GameObject* object;
void Inspector::RunInspector(EditorUtil& values)
{
	object = Hierarchy::node_clicked;

	if (ImGui::Begin("Inspector Window"))
	{
		if (object != NULL) {
			// Display object name
			ImGui::SeparatorText(object->name.c_str());

			// Display tag
			//char tagSearchBuffer;
			strcpy_s(tTag, (std::to_string(object->m_tag->GetTagID())+": " + object->m_tag->GetName()).c_str());
			ImGui::InputText("Tag Type", tTag, MAX_SIZE);

			std::list<Runtime::TagProperty*> tagMenuItems = *Runtime::EngineRuntime::GetTagManager()->GetTags();
			if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
				ImGui::OpenPopup("TagSearchMenu"); 

			if (ImGui::BeginPopup("TagSearchMenu"))
			{
				ImGui::BeginChild("Tag", ImVec2(200, tagMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

				// Loop through the tags and display them
				for (Runtime::TagProperty* tag : tagMenuItems)
				{
					
					std::string tagName = tag->GetName();
					uint32_t tagID = tag->GetTagID();
					//std::string narrowMenuItem(tag.begin(), tag.end());
					// Item selected
					if (ImGui::Selectable((std::to_string(tagID) + ": " + tagName).c_str()))
					{
						// Handle item selection
						std::wcout << L"Selected file: " << tagID << std::endl;

						// Assign tag to object
						object->SetTag(Runtime::EngineRuntime::GetTagManager()->FindTagByID(tagID));

						ImGui::CloseCurrentPopup(); // Close the popup automatically after selecting an item.
					}
				}
				ImGui::EndChild();
				ImGui::EndPopup();
			}
			// Component displays
			for (Runtime::Component* comp : object->GetComponents()) {
				if (dynamic_cast<Runtime::TransformComponent*>(comp)) {
					// Is Transform component //
					Runtime::TransformComponent* transformComp = dynamic_cast<Runtime::TransformComponent*>(comp);
					ImGui::SeparatorText("Transform Position");

					tXStore = transformComp->m_xPos;
					ImGui::InputFloat("X:", &tXStore);

					if ((ImGui::IsItemDeactivatedAfterEdit() && tXStore != transformComp->m_xPos) || tXStore != transformComp->m_xPos && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(transformComp->m_xPos), &tXStore));
						transformComp->m_xPos = tXStore;
					}

					tYStore = transformComp->m_yPos;
					ImGui::InputFloat("Y:", &tYStore);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tYStore != transformComp->m_yPos) || tYStore != transformComp->m_yPos && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(transformComp->m_yPos), &tYStore));
						transformComp->m_yPos = tYStore;
					}

					tXScale = transformComp->m_xScale;
					ImGui::InputFloat("XScale:", &tXScale);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tXScale != transformComp->m_xScale) || tXScale != transformComp->m_xScale && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(transformComp->m_xScale), &tXScale));
						transformComp->m_xScale = tXScale;
					}

					tYScale = transformComp->m_yScale;
					ImGui::InputFloat("YScale:", &tYScale);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tYScale != transformComp->m_yScale) || tYScale != transformComp->m_yScale && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(transformComp->m_yScale), &tYScale));
						transformComp->m_yScale = tYScale;
					}

					tRot = transformComp->m_rotation;
					ImGui::InputFloat("Rotation:", &tRot);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tRot != transformComp->m_rotation) || tRot != transformComp->m_rotation && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(transformComp->m_rotation), &tRot));
						transformComp->m_rotation = tRot;
					}
				}

				/////////////////////////////BOX2D/////////////////////////////
				else if (dynamic_cast<Physics::Box2dComponent*>(comp)) {
					// Is Transform component //
					Physics::Box2dComponent* physicsComp = dynamic_cast<Physics::Box2dComponent*>(comp);
					ImGui::Selectable("Physics Box2D");

					if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
					{
						if (ImGui::Button("Remove Component"))
							object->RemoveComponent(physicsComp);
						ImGui::EndPopup();
					}

					ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup


					tBoxWidth = physicsComp->width;
					ImGui::InputFloat("Width:", &physicsComp->width);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tBoxWidth != physicsComp->width) || tBoxWidth != physicsComp->width && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(physicsComp->width), &tBoxWidth));
						physicsComp->width = tBoxWidth;
					}

					tBoxHeight = physicsComp->height;
					ImGui::InputFloat("Height:", &physicsComp->height);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tBoxHeight != physicsComp->height) || tBoxHeight != physicsComp->height && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(physicsComp->height), &tBoxHeight));
						physicsComp->height = tBoxHeight;
					}

					if (ImGui::Checkbox("Is Dynamic?", &physicsComp->dynamic))
					{
						redoStack->Empty();
						undoStack->Add(new CheckboxCommand(physicsComp->dynamic));
					}
				}

				//////////////////////////////////////////////////////////
				else if (dynamic_cast<Audio::EffectComponent*>(comp)) {
					// Is Effect component //
					Audio::EffectComponent* FXComp = dynamic_cast<Audio::EffectComponent*>(comp);
					ImGui::Selectable("Sound Effect Component");

					if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
					{
						if (ImGui::Button("Remove Component"))
							object->RemoveComponent(FXComp);
						ImGui::EndPopup();
					}
					ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup

					std::wstring effectDestinationFolder = values.destinationFolder;
					effectDestinationFolder += L"Audio"; //Folder location/destination
					std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(effectDestinationFolder); //Implemented in EditorUtil  

					static char searchBuffer[256] = "";
					strcpy_s(searchBuffer, sizeof(searchBuffer), FXComp->fileName.c_str());
					ImGui::InputText("Sound Effect File", searchBuffer, sizeof(searchBuffer));

					// Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
					if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
						ImGui::OpenPopup("FXSearchBarContextMenu");

					//ContextMenu
					if (ImGui::BeginPopup("FXSearchBarContextMenu"))
					{
						ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

						for (const auto& menuItem : contextMenuItems)
						{
							if (menuItem.size() >= 4 &&
								(menuItem.substr(menuItem.size() - 4) == L".mp3" || menuItem.substr(menuItem.size() - 4) == L".wav")) {

								std::string narrowMenuItem(menuItem.begin(), menuItem.end());


								//Item selected 
								if (ImGui::Selectable(narrowMenuItem.c_str()))
								{
									std::string filePath = "Assets/Audio/" + narrowMenuItem;
									FXComp->SetFileName(filePath);

									// Set the selected item in the search buffer
									strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());

									// Import the selected audio file
									ImGui::CloseCurrentPopup(); //Close the pop up automatically after selecting an item.
								}
							}
						}

						ImGui::EndChild();
						ImGui::EndPopup();
					}

					//ImGui::Checkbox("Mute", &FXComp.IsMuted);

					if (ImGui::Checkbox("Loop", &FXComp->loop))
					{
						redoStack->Empty();
						undoStack->Add(new CheckboxCommand(FXComp->loop));
					}

					if (ImGui::Checkbox("Is Delayed", &FXComp->isDelayed))
					{
						redoStack->Empty();
						undoStack->Add(new CheckboxCommand(FXComp->isDelayed));
					}

					//ImGui::InputInt("Delay", &FXComp->delay);
					tDelay = FXComp->delay;
					ImGui::InputInt("Delay", &tDelay); //size of displayed text

					if (tDelay < 0)
					{
						tDelay = 0;
					}
					if ((ImGui::IsItemDeactivatedAfterEdit() && tDelay != FXComp->delay) || tDelay != FXComp->delay && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputInt(&(FXComp->delay), &tDelay));
						FXComp->delay = tDelay;

						tDelay = 0;
					}

					if (ImGui::Checkbox("#Play On Awake", &FXComp->playonawake))
					{
						redoStack->Empty();
						undoStack->Add(new CheckboxCommand(FXComp->playonawake));
					}
				}
				//////////////////////////////////////////////////////////
				else if (dynamic_cast<UI::TextComponent*>(comp)) {

                    UI::TextComponent* textComponent = dynamic_cast<UI::TextComponent*>(comp);

                    ImGui::Selectable("UI Text Component");

                    if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                    {
                        if (ImGui::Button("Remove Component"))
                            object->RemoveComponent(textComponent);
                        ImGui::EndPopup();
                    }
                    ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup

                    //ImGui::InputTextWithHint("Text", UIText, sizeof((char*)TextComp->textToDraw.c_str())); //the displayed text

                    ImGui::InputTextWithHint("Text", UITextStoredInput, UITextInput, MAX_SIZE);

                    if ((ImGui::IsItemDeactivatedAfterEdit() && UITextInput != UITextStoredInput) || UITextInput[0] != 0 && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
                    {
                        redoStack->Empty();
                        undoStack->Add(new InputCommand(UITextStoredInput, UITextInput,MAX_SIZE));
                        strcpy_s(UITextStoredInput, UITextInput);
                        UITextInput[0] = 0;

                        textComponent->SetText(string(UITextStoredInput));
                    }

					std::wstring fontDestinationFolder = values.getFilePath(L"\\Main\\");
					fontDestinationFolder += L"fonts"; //Folder location/destination
					std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(fontDestinationFolder); //Implemented in EditorUtil  

					static char searchBuffer[256] = "";
					strcpy_s(searchBuffer, sizeof(searchBuffer), textComponent->m_fontName.c_str());
					ImGui::InputText("Font File", searchBuffer, sizeof(searchBuffer));

					// Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
					if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
						ImGui::OpenPopup("FontSearchBarContextMenu");

					//ContextMenu
					if (ImGui::BeginPopup("FontSearchBarContextMenu"))
					{
						ImGui::BeginChild("FontContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

						for (const auto& menuItem : contextMenuItems)
						{
							if (menuItem.size() >= 4 && menuItem.substr(menuItem.size() - 4) == L".ttf") {

								std::string narrowMenuItem(menuItem.begin(), menuItem.end());


								//Item selected 
								if (ImGui::Selectable(narrowMenuItem.c_str()))
								{
									std::string filePath = "Main/fonts/" + narrowMenuItem;
									cout << filePath << endl;
									textComponent->SetFontName(filePath);

									// Set the selected item in the search buffer
									strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());

									// Import the selected audio file
									ImGui::CloseCurrentPopup(); //Close the pop up automatically after selecting an item.
								}
							}
						}
						ImGui::EndChild();
						ImGui::EndPopup();
					}
                    // Data
                    int textSize = textComponent->GetTextSize();
                    ImGui::InputInt("Text Size:", &textSize);
                    ImGui::InputInt("X Pos:", &textComponent->m_xPos);
                    ImGui::InputInt("Y Pos:", &textComponent->m_yPos);
                    ImGui::InputInt("Text Width:", &textComponent->m_width);
                    ImGui::InputInt("Text Height:", &textComponent->m_height);
                    textComponent->SetTextSize(textSize);

					// Is UI Text component //
					//UI::UITextComponent* TextComp = dynamic_cast<UI::UITextComponent*>(comp);
					//ImGui::Selectable("UI Text Component");

					//if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
					//{
					//    if (ImGui::Button("Remove Component"))
					//        object->RemoveComponent(TextComp);
					//    ImGui::EndPopup();
					//}
					//ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup

					//--- INPUT TEXT ---
					/*strcpy_s(UITextStoredInput, (TextComp->textToDraw).c_str());
					ImGui::InputText("Text", UITextStoredInput, MAX_SIZE);

					UITextInputStr = string(UITextStoredInput);

					if ((ImGui::IsItemDeactivatedAfterEdit() && UITextInputStr != TextComp->textToDraw) || UITextInputStr != "" && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputString(&(TextComp->textToDraw), &UITextInputStr));
						TextComp->textToDraw = UITextInputStr;

						UITextInputStr = "";
					}*/
					//---
					////ImGui::InputTextWithHint("Text", UIText, sizeof((char*)TextComp->textToDraw.c_str())); //the displayed text

					//ImGui::InputTextWithHint("Text", UITextStoredInput, UITextInput, 8);

					//if ((ImGui::IsItemDeactivatedAfterEdit() && UITextInput != UITextStoredInput) || UITextInput[0] != 0 && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					//{
					//    redoStack->Empty();
					//    undoStack->Add(new InputCommand(UITextStoredInput, UITextInput,MAX_SIZE));
					//    strcpy_s(UITextStoredInput, UITextInput);
					//    UITextInput[0] = 0;

					//    TextComp->textToDraw = string(UITextStoredInput);
					//}

					//--- INPUT SIZE ---
					/*UITextSize = TextComp->FontSize;
					ImGui::InputInt("Font Size", &UITextSize); //size of displayed text

					if ((ImGui::IsItemDeactivatedAfterEdit() && UITextSize != TextComp->FontSize) || UITextSize != 0 && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputInt(&(TextComp->FontSize), &UITextSize));
						TextComp->FontSize = UITextSize;

						UITextSize = 0;
					}*/
					//---


					//--- INPUT FONT ---
					//UITextSize = TextComp->FontSize;
					//ImGui::InputInt("Font Size", &UITextSize); //size of displayed text

					//if ((ImGui::IsItemDeactivatedAfterEdit() && UITextSize != TextComp->FontSize) || UITextSize != 0 && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					//{
					//    redoStack->Empty();
					//    undoStack->Add(new InputInt(&(TextComp->FontSize), &UITextSize));
					//    TextComp->FontSize = UITextSize;

					//    UITextSize = 0;
					//}
					//---
					//UITextStr = string(UIText);
					/*
					UITextStr = string(UIText);


					if (UITextStr != TextComp->textToDraw)
					{
						cout << UITextStr + " : " + TextComp->textToDraw << endl;
					}

					if ((ImGui::IsItemDeactivatedAfterEdit() && UITextStr != TextComp->textToDraw) || UITextStr != TextComp->textToDraw && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						undoStack->Add(new InputString(&UITextStr, &(TextComp->textToDraw)));
						UITextStr = TextComp->textToDraw;
						UITextStr = "";
						strcpy_s(UIText, BLANKCHAR);
					}

					ImGui::InputInt("Font Size", &TextComp->FontSize); //size of displayed text
					//pick between available font options
					ImGui::InputInt("Font Choice", &TextComp->FontChoice);
					if (ImGui::BeginPopupContextItem("Font Choice"))
					{
						ImGui::Text("(1) Pixel,(2) Cheese");
						ImGui::EndPopup();
					}
					if (TextComp->FontChoice > 2) {
						TextComp->FontChoice = 2;
					}
					else if (TextComp->FontChoice < 1) {
						TextComp->FontChoice = 1;
					}

					//pick between available anchor points
					ImGui::InputInt("Anchor Choice", &TextComp->AnchorChoice);
					if (ImGui::BeginPopupContextItem("Anchor Choice"))
					{
						ImGui::Text("(1)Top Left,(2)Top Right,(3)Bottom Left,(4)Bottom Right");
						ImGui::EndPopup();
					}
					if (TextComp->AnchorChoice > 4) {
						TextComp->AnchorChoice = 4;
					}
					else if (TextComp->AnchorChoice < 1) {
						TextComp->AnchorChoice = 1;
					}

					ImGui::InputInt("Anchor Offset X", &TextComp->OffsetChoiceX);//anchor offset X
					ImGui::InputInt("Anchor Offset Y", &TextComp->OffsetChoiceY);//anchor offset X

					ImGui::ColorEdit3("Colour", TextComp->ColourChoice);//colour choice
					*/
				}

				//////////////////////////////////////////////////////
				else if (dynamic_cast<Scripting::ScriptComponent*>(comp)) {
					// Is UI Text component //
					Scripting::ScriptComponent* ScriptComp = dynamic_cast<Scripting::ScriptComponent*>(comp);

					ImGui::Selectable("Script");

					if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
					{
						if (ImGui::Button("Remove Component"))
							object->RemoveComponent(ScriptComp);
						ImGui::EndPopup();
					}

					ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup
					std::wstring scriptDestinationFolder = values.destinationFolder;
					scriptDestinationFolder += L"Scripts";
					std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(scriptDestinationFolder);
					static char searchBuffer[256] = "";
					strcpy_s(searchBuffer, sizeof(searchBuffer), ScriptComp->filePath.c_str());
					ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));

					// Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
					if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
						ImGui::OpenPopup("ScriptSearchBarContextMenu");

					if (ImGui::BeginPopup("ScriptSearchBarContextMenu"))
					{
						ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

						for (const auto& menuItem : contextMenuItems)
						{
							std::string narrowMenuItem(menuItem.begin(), menuItem.end());

							if (ImGui::Selectable(narrowMenuItem.c_str()))
							{
								// Set the file name to the component
								std::string filePath = "Assets/Scripts/" + narrowMenuItem;
								ScriptComp->UpdateScriptFileName(filePath);
								//spriteComp->TextureName = narrowMenuItem;

								// Set the selected item in the search buffer
								strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());

								ImGui::CloseCurrentPopup();
							}
						}

						ImGui::EndChild();
						ImGui::EndPopup();
					}       //end of texture search dropdown
				}

				///////////////////////////SPRITE RENDERER////////////////////////////////
				else if (dynamic_cast<Graphics::SpriteRenderComponent*>(comp)) {
					// Is Sprite Render component //
					Graphics::SpriteRenderComponent* SpriteComp = dynamic_cast<Graphics::SpriteRenderComponent*>(comp);
					ImGui::Selectable("Sprite Renderer");
					if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
					{
						if (ImGui::Button("Remove Component"))
							object->RemoveComponent(SpriteComp);
						ImGui::EndPopup();
					}
					ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup


					tSWidth = SpriteComp->w;
					ImGui::InputFloat("#Width:", &tSWidth);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tSWidth != SpriteComp->w) || tSWidth != SpriteComp->w && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(SpriteComp->w), &tSWidth));
						SpriteComp->w = tSWidth;
					}

					tSHeight = SpriteComp->h;
					ImGui::InputFloat("#Height:", &tSHeight);
					if ((ImGui::IsItemDeactivatedAfterEdit() && tSHeight != SpriteComp->h) || tSHeight != SpriteComp->h && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputFloat(&(SpriteComp->h), &tSHeight));
						SpriteComp->h = tSHeight;
					}

					std::wstring spriteDestinationFolder = values.destinationFolder;
					spriteDestinationFolder += L"Images";
					std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(spriteDestinationFolder);

					static char searchBuffer[256] = "";
					strcpy_s(searchBuffer, sizeof(searchBuffer), SpriteComp->GetTextureName().c_str());
					ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));

					// Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
					if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
						ImGui::OpenPopup("ImageSearchBarContextMenu");

					if (ImGui::BeginPopup("ImageSearchBarContextMenu"))
					{
						ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

						for (const auto& menuItem : contextMenuItems)
						{
							std::string narrowMenuItem(menuItem.begin(), menuItem.end());

							if (ImGui::Selectable(narrowMenuItem.c_str()))
							{
								std::wcout << L"Selected file: " << menuItem << std::endl;

								// Set the file name to the component
								Graphics::SpriteRenderComponent* spriteComp = dynamic_cast<Graphics::SpriteRenderComponent*>(comp);
								std::string filePath = "Assets/Images/" + narrowMenuItem;
								spriteComp->SetTextureName(filePath);
								//spriteComp->m_textureName = filePath;
								//spriteComp->TextureName = narrowMenuItem;

								// Set the selected item in the search buffer
								strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());

								ImGui::CloseCurrentPopup();
							}
						}

						ImGui::EndChild();
						ImGui::EndPopup();
					}       //end of texture search dropdown
				}
				//if (dynamic_cast<Physics::Box2dComponent*>(comp)) {
					// Is Transform component
					//Physics::Box2dComponent* box2dComp = dynamic_cast<Physics::Box2dComponent*>(comp);
					//ImGui::SeparatorText("Physics Box2D");
					//ImGui::Checkbox("Box 2D", box2dComp->);
					//inputBox.InputVar();
					//inputBox2.InputVar();
					//ImGui::Checkbox("World Gravity", &values.WorldGravity);
				//}

				//////////////////////////////////////////////////////////

				else if (dynamic_cast<Audio::MusicComponent*>(comp)) {
					// Is Sprite Render component
					Audio::MusicComponent* MusicComp = dynamic_cast<Audio::MusicComponent*>(comp);

					std::wstring audioDestinationFolder = values.destinationFolder;
					audioDestinationFolder += L"Audio"; //Folder location/destination
					std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(audioDestinationFolder); //Implemented in EditorUtil  
					ImGui::Selectable("Music Source");

					if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
					{
						if (ImGui::Button("Remove Component"))
							object->RemoveComponent(MusicComp);
						ImGui::EndPopup();
					}

					static char searchBuffer[256] = "";
					strcpy_s(searchBuffer, sizeof(searchBuffer), MusicComp->fileName.c_str());
					ImGui::InputText("Sound File", searchBuffer, sizeof(searchBuffer));

					// Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
					if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
						ImGui::OpenPopup("MusicSearchBarContextMenu");

					//ImGui::SameLine();

					//ContextMenu
					if (ImGui::BeginPopup("MusicSearchBarContextMenu"))
					{
						ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

						for (const auto& menuItem : contextMenuItems)
						{
							std::string narrowMenuItem(menuItem.begin(), menuItem.end());

							//Item selected 
							if (ImGui::Selectable(narrowMenuItem.c_str()))
							{
								//SetSelectedItem(values, menuItem);
								// Set the selected item in the search buffer
								strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());
								std::string filePath = "Assets/Audio/" + narrowMenuItem;
								MusicComp->fileName = filePath;
								// Import the selected audio file
								ImGui::CloseCurrentPopup(); //Close the pop up automatically after selecting an item.
							}
						}

						ImGui::EndChild();
						ImGui::EndPopup();
					}

					//Mix_Music* Music;
					//string test = values.wstringTochar(values.selectedAudioFile.c_str());
					//Music = Mix_LoadMUS(test.c_str());

					//MusicComponent(SoundManager::Instance(), test.c_str(), &values.playOnAwake, Music);

					// Display the selected item next to the search bar 
					//ImGui::Text("Selected Item: %ls", values.selectedAudioFile.c_str());
					//ImGui::Checkbox("Mute", /*&values.isMuted*/ MusicComp->isMuted);

					if (ImGui::Checkbox("Play On Awake", &MusicComp->playonawake))
					{
						redoStack->Empty();
						undoStack->Add(new CheckboxCommand(MusicComp->playonawake));
					}

					tVol = MusicComp->volume;
					ImGui::InputInt("% Volume", &tVol); //size of displayed text
					if (tVol > 100)
					{
						tVol = 100;
					}
					else if (tVol < 0)
					{
						tVol = 0;
					}
					if ((ImGui::IsItemDeactivatedAfterEdit() && tVol != MusicComp->volume) || tVol != MusicComp->volume && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
					{
						redoStack->Empty();
						undoStack->Add(new InputInt(&(MusicComp->volume), &tVol));
						MusicComp->volume = tVol;

						tVol = 0;
					}
				}
				//////////////////////////////////////////////////////////

			}
			if (ImGui::Button("Add Component"))
			{
				ImGui::OpenPopup("Add New Component");
			}
			if (ImGui::BeginPopupContextItem("Add New Component"))
			{
				if (ImGui::Button("Add Sprite Renderer") && (object->GetComponent<Graphics::SpriteRenderComponent>() == nullptr)) //if there isn't already a sprite renderer component
				{
					object->AddComponent(new Graphics::SpriteRenderComponent(object->GetID()));
				}
				if (ImGui::Button("Add Physics Box2D")) //if there isn't already a sprite renderer component
				{
					//object->AddComponent(new Physics::Box2dComponent(1.0, 1.0, true, 1.0, 1.0));
					object->AddComponent(new Physics::Box2dComponent(object->GetID(), 1.0, 1.0, true));
				}
				if (ImGui::Button("Add Script")) //if there isn't already a sprite renderer component
				{
					object->AddComponent(new Scripting::ScriptComponent());
				}
				if (ImGui::Button("Add Music Component")) //if there isn't already a sprite renderer component
				{
					object->AddComponent(new Audio::MusicComponent(SoundManager::Instance(), object->GetID()));
				}
				if (ImGui::Button("Add Effect Component")) //if there isn't already a sprite renderer component
				{
					object->AddComponent(new Audio::EffectComponent(SoundManager::Instance(), object->GetID()));
				}
				if (ImGui::Button("Add Text Component")) //if there isn't already a sprite renderer component
                {
                    object->AddComponent(new UI::TextComponent(object->GetID()));
                }
				ImGui::EndPopup();
			}
		}
		ImGui::End();
	}
}