#include "AnimatedSprite.h"

AnimatedSprite::AnimatedSprite(const std::string& filename, sf::Vector2u frame_size, int padding) : _sprite(_texture), _frameSize(frame_size), _padding(padding)
{
	if(!_texture.loadFromFile(filename))
	{
		std::cout<<"Failed to load the texture sheet: " + filename + "\n";
	}
	_sprite.setTexture(_texture, true);
	_frames = CalculateFrames();
	MoveSpriteFrame();

};
AnimatedSprite::AnimatedSprite(sf::Texture& texture, sf::Vector2u frame_size, int padding) : _texture(texture), _sprite(_texture), _frameSize(frame_size), _padding(padding)
{
	_frames = CalculateFrames();
	MoveSpriteFrame();
}

void AnimatedSprite::Render(sf::RenderWindow& window)
{
	window.draw(_sprite);
}


void AnimatedSprite::Play()
{
	_frameIt = 0;
	_playbackTimer = 0.0f;
	_isPlaying = true;
	MoveSpriteFrame();
}

void AnimatedSprite::Stop()
{
	_frameIt = 0;
	_playbackTimer = 0.0f;
	_isPlaying = false;
	MoveSpriteFrame();
}

void AnimatedSprite::Pause()
{
	_isPlaying = false;
}

void AnimatedSprite::Resume()
{
	_isPlaying = true;
}

void AnimatedSprite::Update(const float dt)
{
	if (_isPlaying)
	{
		//If playback is 0 we prevent the crash resulting from dividing by 0
		if (_playbackRate == 0) return;

		bool is_swap_ready = false;

		_playbackTimer += dt;
		float frameTime = 1.0f / _playbackRate;

		//Swap frames unil playbackTimer is smaller than frameTime
		while (_playbackTimer >= frameTime)
		{
			_playbackTimer -= frameTime;

			_frameIt++;
			if (_frameIt >= _frameCount)
			{
				_frameIt = 0;
			}
			is_swap_ready = true;
		}

		if (is_swap_ready)
		{
			MoveSpriteFrame();
			is_swap_ready = false;
		}
	}
}

void AnimatedSprite::MoveSpriteFrame()
{
	_sprite.setTextureRect(_frames[_frameIt]);
}

std::vector<sf::IntRect> AnimatedSprite::CalculateFrames()
{
	//Check frame size to avoid dividing by 0
	if (_frameSize.x == 0 || _frameSize.y == 0)
	{
		std::cout << "Frame size is 0 for X or Y \n";
		return _frames;
	}

	//Calculate how many rows and columns are in the spritesheet
	int row_count = _texture.getSize().y / _frameSize.y;
	int column_count = _texture.getSize().x / _frameSize.x;

	//Calculate the amount of frames and size the vector appropriately
	_frameCount = row_count * column_count;
	std::vector<sf::IntRect> vector;
	vector.reserve(_frameCount * 2);

	//Construct a separate rect for each frame and store it in a vector
	for (int i = 0; i < _frameCount; i++)
	{
		//Calculating the X and Y position for the rect
		int xpos, ypos;
		xpos = _frameSize.x * (i % column_count);
		ypos = _frameSize.y * (i / column_count);

		//Calculate the rect parameters using the X and Y position and frameSize
		sf::Vector2i rpos, rsize;
		rpos = { xpos, ypos};
		rsize = {(int)_frameSize.x,(int)_frameSize.y };

		//Construct the rect and emplace it in the vector
		sf::IntRect rect = sf::IntRect(rpos, rsize);
		vector.emplace_back(rect);
	}

	//return the final vector
	return vector;
}
