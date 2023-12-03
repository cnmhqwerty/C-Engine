#include "GameWindow.h"

Editor::GameWindow::GameWindow() : m_activeLoop(nullptr), m_windowOpen(false)
{
}

Editor::GameWindow::~GameWindow()
{
	if (m_activeLoop) { delete m_activeLoop; }
}

void Editor::GameWindow::OpenWindow()
{
	// Check if the window is open
	if (m_windowOpen) { CloseWindow(); return; }
	m_windowOpen = true;

	// Open window
	m_activeLoop = new Runtime::GameLoop();

	// Create thread
	std::thread gameWindowThread(&Runtime::GameLoop::RunLoop, m_activeLoop);

	// Join thread
	gameWindowThread.join();

	// Open Window (UI)
}

void Editor::GameWindow::CloseWindow()
{
	// Check window is open
	if (!m_windowOpen) { return; }
	m_windowOpen = false;

	// Exit loop
	m_activeLoop->ExitLoop();

	// Delete game loop
	if (m_activeLoop) { delete m_activeLoop; }

	// Close window (UI)

}

void Editor::GameWindow::PauseWindow()
{
	// Check game window exists
	if (!m_windowOpen) { return; }

	// Pause game loop
	m_activeLoop->PauseLoop();
}
