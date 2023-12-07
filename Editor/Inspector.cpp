#include "Inspector.h"
#include "Hierarchy.h"
#include "Editor.h"
#include "../Runtime/GameObject.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <EditorUtil.h>
#include <EditVariables.h>
#include <UIComponent.h>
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
            ImGui::SeparatorText(object->name.c_str());
            for (Runtime::Component* comp : object->GetComponents()) {
                if (dynamic_cast<Runtime::TransformComponent*>(comp)) {
                    // Is Transform component //
                    Runtime::TransformComponent* transformComp = dynamic_cast<Runtime::TransformComponent*>(comp);
                    ImGui::SeparatorText("Transform Position");

                    ImGui::InputFloat("X:", &transformComp->m_xPos);
                    if ((ImGui::IsItemDeactivatedAfterEdit()&& tXStore != transformComp->m_xPos) || tXStore != transformComp->m_xPos && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
                    {
                        undoStack->Add(new InputFloat(&tXStore, &(transformComp->m_xPos)));
                        tXStore = transformComp->m_xPos;
                        //tXStore = 0;
                    }

                    ImGui::InputFloat("Y:", &transformComp->m_yPos);
                    if ((ImGui::IsItemDeactivatedAfterEdit() && tYStore != transformComp->m_yPos) || tYStore != transformComp->m_yPos && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
                    {
                        undoStack->Add(new InputFloat(&tYStore, &(transformComp->m_yPos)));
                        tYStore = transformComp->m_yPos;
                        //tYStore = 0;
                    }
                }

                //////////////////////////////////////////////////////////
                if (dynamic_cast<UI::UITextComponent*>(comp)) {
                    // Is UI Text component //
                    UI::UITextComponent* TextComp = dynamic_cast<UI::UITextComponent*>(comp);
                    ImGui::Selectable("UI Text Component");

                    if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                    {
                        if (ImGui::Button("Remove Component"))
                            object->RemoveComponent(TextComp);
                        ImGui::EndPopup();
                    }
                    ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup

                    //--- INPUT TEXT ---
                    strcpy_s(UITextStoredInput, (TextComp->textToDraw).c_str());
                    ImGui::InputText("Text", UITextStoredInput, MAX_SIZE);

                    UITextInputStr = string(UITextStoredInput);

                    if ((ImGui::IsItemDeactivatedAfterEdit() && UITextInputStr != TextComp->textToDraw) || UITextInputStr != "" && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
                    {
                        redoStack->Empty();
                        undoStack->Add(new InputString(&(TextComp->textToDraw), &UITextInputStr));
                        TextComp->textToDraw = UITextInputStr;

                        UITextInputStr = "";
                    }
                    //---

                    //--- INPUT SIZE ---
                    UITextSize = TextComp->FontSize;
                    ImGui::InputInt("Font Size", &UITextSize); //size of displayed text

                    if ((ImGui::IsItemDeactivatedAfterEdit() && UITextSize != TextComp->FontSize) || UITextSize != 0 && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
                    {
                        redoStack->Empty();
                        undoStack->Add(new InputInt(&(TextComp->FontSize), &UITextSize));
                        TextComp->FontSize = UITextSize;

                        UITextSize = 0;
                    }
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
                }

                ///////////////////////////////////////////////////////////
                if (dynamic_cast<Graphics::SpriteRenderComponent*>(comp)) {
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
                    ImGui::InputFloat("Width:", &SpriteComp->w);
                    ImGui::InputFloat("Height:", &SpriteComp->h);

                    std::wstring spriteDestinationFolder = values.destinationFolder;
                    spriteDestinationFolder += L"Images";
                    std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(spriteDestinationFolder);
                    static char searchBuffer[256] = "";
                    ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));

                    // Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
                    if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                        ImGui::OpenPopup("SearchBarContextMenu");

                    if (ImGui::BeginPopup("SearchBarContextMenu"))
                    {
                        ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

                        for (const auto& menuItem : contextMenuItems)
                        {
                            std::string narrowMenuItem(menuItem.begin(), menuItem.end());

                            if (ImGui::Selectable(narrowMenuItem.c_str()))
                            {
                                std::wcout << L"Selected file: " << menuItem << std::endl;
                                SpriteComp->TextureName = narrowMenuItem;
                                //SpriteComp->SetTexture(); <<----- needs global graphics first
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

                if (dynamic_cast<Audio::MusicComponent*>(comp)) {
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
                    ImGui::InputText("Sound File", searchBuffer, sizeof(searchBuffer));

                    // Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
                    if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                        ImGui::OpenPopup("SearchBarContextMenu");

                    //ImGui::SameLine();

                    //ContextMenu
                    if (ImGui::BeginPopup("SearchBarContextMenu"))
                    {
                        ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

                        for (const auto& menuItem : contextMenuItems)
                        {
                            std::string narrowMenuItem(menuItem.begin(), menuItem.end());

                            //Item selected 
                            if (ImGui::Selectable(narrowMenuItem.c_str()))
                            {
                                std::wcout << L"Selected file: " << menuItem << std::endl;
                                //SetSelectedItem(values, menuItem);

                                // Set the selected item in the search buffer
                                strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());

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
                    ImGui::Checkbox("Play On Awake", &values.playOnAwake);
                    ImGui::SliderInt("% Volume", &values.volume, 0, 100);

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
                    object->AddComponent(new Graphics::SpriteRenderComponent(1.0, 1.0));
                }
                if (ImGui::Button("Add Physics Box2D") /* && (object->GetComponent<Physics::Box2dComponent>() == nullptr)*/) //if there isn't already a sprite renderer component
                {
                    //object->AddComponent(new Physics::Box2dComponent(1.0, 1.0,true,1.0,1.0));
                    cout << "should add box2d" << endl;
                }
                if (ImGui::Button("Add Physics Rigidbody") /* && (object->GetComponent<Physics::Box2dComponent>() == nullptr)*/) //if there isn't already a sprite renderer component
                {
                    //object->AddComponent(new Physics::Rigidbody Component(1.0, 1.0,true,1.0,1.0));
                }
                if (ImGui::Button("Add Music Component") && (object->GetComponent<Audio::MusicComponent>() == nullptr)) //if there isn't already a sprite renderer component
                {
                    cout << "should add Music" << endl;
                    //object->AddComponent(new Audio::MusicComponent());
                }
                if (ImGui::Button("Add UI Text Component") && (object->GetComponent<Audio::MusicComponent>() == nullptr)) //if there isn't already a sprite renderer component
                {
                    object->AddComponent(new UI::UITextComponent());
                }
                ImGui::EndPopup();
            }
        }
        ImGui::End();
    }
}