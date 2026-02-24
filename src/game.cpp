/* Copyright (c) 2026. LetTheMiceFree. */
#include "game.h"

#include "component.h"

#include <numeric>
#include "SDL3_image/SDL_image.h"


int entityCount = 0;

GameApp::GameApp ()
{
	if (SDL_Init (SDL_INIT_VIDEO) == false)
		{
			SDL_LogCritical (1, "SDL failed to initialize! %s", SDL_GetError ());
			abort ();
		}
	window = SDL_CreateWindow (AppTitle.c_str (), 800, 600, 0);
	if (window == nullptr)
		{
			SDL_LogCritical (1, "SDL failed to create window! %s", SDL_GetError ());
			abort ();
		}
	renderer = SDL_CreateRenderer (window, nullptr);
	if (renderer == nullptr)
		{
			SDL_LogCritical (1, "SDL failed to create renderer! %s", SDL_GetError ());
			abort ();
		}

	SDL_SetRenderVSync (renderer, true);

	SDL_Time time;
	SDL_GetCurrentTime (&time);
	SDL_srand (time);

	leftRune = new LeftRuneEntity (this);
	midRune = new MidRuneEntity(this);
	rightRune = new RightRuneEntity (this);
	entities.push_back (leftRune);
	entities.push_back (midRune);
	entities.push_back (rightRune);

	Runes = IMG_LoadTexture (renderer, "res/runes.png");
	if (Runes == nullptr)
	{
	SDL_LogWarn (1, "SDL failed to load images! %s", SDL_GetError ());
	}
	SDL_SetTextureScaleMode (Runes, SDL_SCALEMODE_NEAREST);

}

GameApp::~GameApp ()
{
	SDL_DestroyRenderer (renderer);
	SDL_DestroyWindow (window);
	SDL_Quit ();
}

void
GameApp::CalculateFPS (const float DeltaTime)

{
	frames.push_back (DeltaTime);
	if (frames.size () > MAX_SAMPLES)
		{
			frames.erase (frames.begin ());
		}
	const float sum = std::accumulate (frames.begin (), frames.end (), 0.0f);
	const float average = sum / static_cast<float> (frames.size ());
	avg_fps = average > 0 ? 1.0f / average : 0;
}

void
Drawable::Draw (GameApp *app)
{
	const auto *filter_entity = dynamic_cast<Entity *> (this);
	SDL_FRect dst = { 0 };
	const TransformComponent *transform
		= filter_entity->GetComponentIfExists<TransformComponent> ();
	dst.x = transform->position.x;
	dst.y = transform->position.y;
	dst.w = transform->size.x;
	dst.h = transform->size.y;

	auto [r, g, b, a] = filter_entity->GetComponentIfExists<ColorComponent> ()->color;
	SDL_SetRenderDrawColor (app->renderer, r, g, b, a);

	SDL_RenderFillRect (app->renderer, &dst);
}

LeftRuneEntity::LeftRuneEntity (const GameApp *app)
{

	SDL_Point window_size = { 0 };
	SDL_GetWindowSize (app->window, &window_size.x, &window_size.y);

	float yDiff = (window_size.y / 2.f);

	const auto pos = (SDL_FPoint){ static_cast<float> ((window_size.x) / 2.f) / 2.f - 60.f,
								   static_cast<float> (window_size.y)- yDiff };
	constexpr auto size = (SDL_FPoint){ 128.f, 128.f };
	constexpr auto color = (SDL_Color){ 255u, 125u, 0u, 255u };

	components.push_back (new TransformComponent (pos, size));
	components.push_back (new ColorComponent (color));
	components.push_back (new PointAccumulatorComponent ());
}

MidRuneEntity::MidRuneEntity(const GameApp* app)
{
	SDL_Point window_size = { 0 };
	SDL_GetWindowSize (app->window, &window_size.x, &window_size.y);
	float yDiff = (window_size.y / 2.f);
	const auto pos = (SDL_FPoint){ static_cast<float> (window_size.x) / 2.f - 60.f,
								   static_cast<float> (window_size.y) - yDiff };
	constexpr auto size = (SDL_FPoint){ 128.f, 128.f };
	constexpr auto color = (SDL_Color){ 255u, 125u, 0u, 255u };

	components.push_back (new TransformComponent (pos, size));
	components.push_back (new ColorComponent (color));
	components.push_back (new PointAccumulatorComponent ());
}

RightRuneEntity::RightRuneEntity(const GameApp* app)
{
	SDL_Point window_size = { 0 };
	SDL_GetWindowSize (app->window, &window_size.x, &window_size.y);

	float diff = (window_size.x /2.f) / 2.f;
	float yDiff = (window_size.y / 2.f);
	const auto pos = (SDL_FPoint){ static_cast<float> (window_size.x) - diff - 60.f,
								   static_cast<float> (window_size.y)-yDiff  };
	constexpr auto size = (SDL_FPoint){ 128.f, 128.f };
	constexpr auto color = (SDL_Color){ 255u, 125u, 0u, 255u };

	components.push_back (new TransformComponent (pos, size));
	components.push_back (new ColorComponent (color));
	components.push_back (new PointAccumulatorComponent ());
}
