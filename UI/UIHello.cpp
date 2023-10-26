#include "stdafx.h"
#include <iostream>

#include "../Graphics/SDL2/include/SDL.h"
namespace UI
{
	/*void UIHello()
	{
		std::cout << "hello from UI" << std::endl;
	}
	*/


	//MAKE RIGHT CLICK OPEN A MENU TO ALLOW USER TO MAKE THESE THINGS

	void ButtonSpawn()
	{
		//edit this to make it spawn a button using sdr2
		//make button have text and be editable (Button Colour and size)
		//make it so the button can be dragged around

		//SDL_Rect Butt0 = {288,208,100,100};    to make button (uses TextMaker to label buttons)

		//make list of buttons to pushback to (std::list<SDL_Rect *> Buttons)
		//Pushback into the list (Buttons.push_back(&Butt0))

		//Drag and drop using (SDL_Point ClickyMovePlace)

		/*full code for the mouse dragging button is :
		  case SDL_MOUSEBUTTONDOWN:
			if (!leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
			{
				leftMouseButtonDown = true;

				for (auto Butt : Buttons)
				{
					if (SDL_PointInRect(&mousePos,Butt))
					{
						selectedBtn = Butt;
						ClickyMovePlace.x = mousePos.x - Butt->x;
						ClickyMovePlace.y = mousePos.y - Butt->y;

						break;
					}
				}
			}
			break;
		*/


		//link button spawn to a keypress (TEMP)
	}
	void TextMaker()
	{
		//used to make editable text boxes on canvas (dragable and change text size)
		//can be used in button maker code to label buttons

		//link to key press(TEMP)
	}

	void CanvasMaker()
	{
		//make a canvas that the button can only spawn on and be moved around on

		//link canvas spawn to one keypress (TEMP)
	}
}