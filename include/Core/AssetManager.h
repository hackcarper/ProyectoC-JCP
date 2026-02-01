#pragma once
#include <string>
#include <unordered_map>

namespace sf
{
	class Texture;
}

class AssetManager
{
	public:
		~AssetManager();
		static AssetManager* getInstance();sf::Texture* loadTexture(const char* assetPath);
		sf::Texture* getTexture(const char* assetPath) const;
		void clear();

	private:
		static AssetManager* s_instance;
		std::unordered_map<std::string, sf::Texture*> m_texturePathToTexture;
};