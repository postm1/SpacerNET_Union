// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {

	// world-space position -> screen pixel coordinates
	// (the same projection math as in AB_Debug::ManageLines / GetProjection)
	static bool WorldToPixel(zVEC3 world, float& px, float& py)
	{
		auto pCamera = ogame->GetCamera();
		if (!pCamera)
			return false;

		px = FLT_MAX;
		py = FLT_MAX;

		pCamera->Activate();

		zVEC3 vec = pCamera->camMatrix * world;
		if (vec[2] <= 0)
			return false;

		pCamera->Project(&vec, px, py);

		return px != FLT_MAX && py != FLT_MAX;
	}

	void SpacerApp::RenderAxis()
	{
		if (!ogame->GetCamera() || !ogame->GetCamera()->GetVob())
			return;

		static zCView* pViewBack = NULL;
		static zCView* pViewText = NULL;
		static bool isActive = false;

		if (!theApp.options.GetIntVal("showAxisSystem"))
		{
			if (isActive)
			{
				isActive = false;
				screen->RemoveItem(pViewBack);
				screen->RemoveItem(pViewText);
			}

			return;
		}

		if (!isActive)
		{
			if (!pViewBack)
			{
				pViewBack = new zCView(0, 0, SCREEN_MAX, SCREEN_MAX);
				pViewBack->SetFont("FONT_OLD_10_WHITE.TGA");
				pViewBack->SetFontColor(zCOLOR(255, 255, 255, 255));

				pViewBack->SetSizeSquare(1800);
				pViewBack->InsertBack("BLACK.TGA");
				pViewBack->alphafunc = zRND_ALPHA_FUNC_BLEND;
				pViewBack->alpha = 120;

				pViewBack->SetCenterXY();
				pViewBack->SetY(20);
			}

			if (!pViewText)
			{
				// IMPORTANT! Axis letters are drawn on a separate FULLSCREEN overlay view.
				// zCView::Print coordinates in a child view are LOCAL virtual coords
				// (see BlitText: pposx + nax(text->posx) in the engine source), but we
				// get letters positions in screen (root) virtual coords. Printing into
				// the moved/resized pViewBack would offset them, so we print into a
				// fullscreen view, where local coords == screen virtual coords
				// (exactly like AB_Debug::viewText or pViewTrigger do).
				pViewText = new zCView(0, 0, SCREEN_MAX, SCREEN_MAX);
				pViewText->SetFont("FONT_OLD_10_WHITE.TGA");
				pViewText->SetFontColor(zCOLOR(255, 255, 255, 255));
			}

			// Insert the text view after the backdrop, so it is drawn on top of it
			screen->InsertItem(pViewBack);
			screen->InsertItem(pViewText);

			isActive = true;
		}

		auto vob = ogame->GetCamera()->GetVob();

		zVEC3 camPos = vob->GetPositionWorld();
		zVEC3 camAt = vob->GetAtVectorWorld();
		zVEC3 camUp = vob->GetUpVectorWorld();

		const float distAxis = 250.0f;	// Offset from camera forward (so it is not cut by the near plane)
		const float sizeAxis = 30.0f;

		// Move the widget up along the camera LOCAL Y axis (a bit above the center)
		zVEC3 pos = camPos + camAt * distAxis + camUp * 120.0f;

		pViewText->ClrPrintwin();

		zlineCache->Line3D(pos, pos + zVEC3(sizeAxis, 0, 0), GFX_RED, 0);
		zlineCache->Line3D(pos, pos + zVEC3(0, sizeAxis, 0), GFX_GREEN, 0);
		zlineCache->Line3D(pos, pos + zVEC3(0, 0, sizeAxis), GFX_YELLOW, 0);

		// Axis letters: place them just past the axes ends, along the projected
		// axis direction in screen space, so they never overlap the lines
		const zVEC3 axisDirs[3] = { zVEC3(sizeAxis, 0, 0), zVEC3(0, sizeAxis, 0), zVEC3(0, 0, sizeAxis) };
		const zCOLOR axisColors[3] = { GFX_RED, GFX_GREEN, GFX_YELLOW };
		zSTRING axisTexts[3] = { "x", "y", "z" };

		float originPx = 0, originPy = 0;
		bool hasOrigin = WorldToPixel(pos, originPx, originPy);

		int fontHpx = screen->nax(pViewText->FontY());

		for (int i = 0; i < 3; i++)
		{
			float ex = 0, ey = 0;
			if (!WorldToPixel(pos + axisDirs[i], ex, ey))
				continue;

			float dirX = 0, dirY = 0;
			if (hasOrigin)
			{
				dirX = ex - originPx;
				dirY = ey - originPy;
			}

			float dirLen = sqrtf(dirX * dirX + dirY * dirY);
			if (dirLen > 1.0f)
			{
				dirX /= dirLen;
				dirY /= dirLen;
			}
			else
			{
				// Axis points almost straight at the camera, place the letter above the origin
				dirX = 0;
				dirY = -1;
			}

			int textW = pViewText->FontSize(axisTexts[i]);

			// Anchor the letter past the line end, centered perpendicular to it
			int x = pViewText->anx(ex + dirX * 4.0f - screen->nax(textW) / 2.0f);
			int y = pViewText->any(ey + dirY * 4.0f - fontHpx / 2.0f);

			zClamp(y, pViewText->FontY(), 8191 - pViewText->FontY());
			zClamp(x, 0, 8191 - textW);

			pViewText->SetFontColor(axisColors[i]);
			pViewText->Print(x, y, axisTexts[i]);
		}
	}

}
