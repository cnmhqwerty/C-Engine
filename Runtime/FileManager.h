#include "stdafx.h"
#pragma once

namespace Runtime {
	class FileManager {
		void SaveObject();
		void SaveComponent();
		void LoadObject();
		void LoadComponent();
	public:
		FileManager();
		virtual ~FileManager() = 0;

		void SerialiseData();
		void DeserialiseDate();
	};
}