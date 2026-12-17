

namespace GOTHIC_ENGINE {


	
	// Add your code here . . .
	SpacerApp::SpacerApp()
	{
		
		this->pickedVob = NULL;
		this->pickedVobBBoxMode = false;
		this->pickMenuActive = false;
		this->pickMenuHoverVob = NULL;
		this->dynLightCompile = false;
		this->levelReady = false;
		this->dataFilled = false;
		this->pickedWaypoint = NULL;
		this->pickedWaypoint2nd = NULL;
		this->current_object = NULL;
		this->selectedWaypointForNet = NULL;
		this->mouseClicksBlockedTime = 0;
		this->isMerged = false;
		this->isMergingMeshNow = false;
		this->isLoadingMeshNow = false;
		this->isMesh = false;
		this->hideWindows = false;
		this->hideWindowsForce = false;
		this->treeToCopy = NULL;
		this->moverVob = NULL;
		this->triggerVob = NULL;
		this->triggerBaseVob = NULL;
		this->m_kf_pos = 0;
		this->event_sourcevob = NULL;
		this->isExit = false;
		this->selectedWpForCreateIsBlocked = false;
		this->g_bIsPlayingGame = false;
		this->g_bInsertNPCs = false;
		this->nextInsertBlocked = false;
		this->currentVobRender = NULL;
		this->selectNextVob = true;
		this->turnWpMode = TurnWpMode::NONE;
		this->isVobParentChange = false;
		this->firstZenLoad = false;
		this->currenItemRender = NULL;
		this->search.cur_vob = NULL;
		this->search.cur_vob_convert = NULL;
		this->search.lastFoundCount = 0;
		this->vobListSelectedIndex = 0;
		this->firstTimeZenSaved = false;
		this->pluginsChecked = false;
		this->isGrattControlActive = false;
		this->isNextCopyVobInsertNear = false;
		this->showRespawnOnVobs = false;
		this->showRespawnOnVobsRadius = 7500;
		this->nextInsertionIsTempPfx = false;
		this->bDebugSpacerLoadMesh = false;
		this->globalParent = NULL;
		this->isBboxChangeMod = false;
		this->foundBadVisualNoExist = false;

		this->floorVob = NULL;
		this->s_pLightSphereMesh = NULL;
		this->vobLightSelected = NULL;

		this->bboxMinsVob = NULL;
		this->bboxMaxsVob = NULL;

		this->zSpyActive = false;
		this->zSpyLevel = 5;
		this->spacerWasInit = false;
		this->filterMatWindowActive = false;
		this->showScreenInfo = true;
		this->cameraMoveWithVobActive = false;
		this->wasCopiedPressed = false;
		this->showVobVisualInfo = false;
		this->holdTime = false;
		this->showAfterWorldCompileMessage = false;
		this->vobListVisualActive = false;

		this->rotMod = zMH_VIEW;

		this->spcOpt.Init("spacer_net.ini", true);
		
		this->restorator.Init();



		
		this->renameOptions.startNumber = 0;
		this->renameOptions.type = 1;
		this->mouseWheelKeyCodeG1 = 0;

		//help vobs
		for (int i = 0; i < 6; i++)
		{
			sides[i] = NULL;
		}

		this->isNewBalanceMod = false;

		this->pLightDx11 = NULL;

		this->timeNotSaved = 0;
		this->timerAutoSave = 0;
		this->changesWereMade = false;
		this->changesAfterAutoSaveWereMade = false;
		this->groupVobRemoval = false;
		this->groupVobRemovalCount = 0;

		updateMatrix.ResetMatrixUpdate();
		

		this->spawnHour = this->spawnMinute = 0;
	}


	void SpacerApp::SetExportsFuncs()
	{
		this->exports.toggleUIElement = (callInt2Func)GetProcAddress(module, "Export_ToggleUIElement");
		this->exports.getShaString = (callVoidFunc)GetProcAddress(module, "Export_GetSha256");
		this->exports.Fill_MatFilter_Filters = (callVoidFunc)GetProcAddress(module, "Fill_MatFilter_Filters");
		this->exports.Clear_MatFilter_Filters = (callVoidFunc)GetProcAddress(module, "Clear_MatFilter_Filters");
		this->exports.AddMatByMatFilterName = (callVoidFunc)GetProcAddress(module, "AddMatByMatFilterName");
		this->exports.MatFilter_SelectFilterByIndex = (callVoidFunc)GetProcAddress(module, "MatFilter_SelectFilterByIndex");
		this->exports.MatFilter_SelectMaterialByAddr = (callVoidFunc)GetProcAddress(module, "MatFilter_SelectMaterialByAddr");
		this->exports.MatFilter_ToggleWindow = (callVoidFunc)GetProcAddress(module, "MatFilter_ToggleWindow");
		this->exports.MatFilter_SetTextureColor = (callVoidFunc)GetProcAddress(module, "MatFilter_SetTextureColor");
		this->exports.MatFilter_SendTexture = (callVoidFunc)GetProcAddress(module, "MatFilter_SendTexture");
		this->exports.MatFilter_UpdateTextureSize = (callVoidFunc)GetProcAddress(module, "MatFilter_UpdateTextureSize");
		this->exports.MatFilter_Clear = (callVoidFunc)GetProcAddress(module, "MatFilter_Clear");
		this->exports.MatFilter_UpdateTextureBit = (callVoidFunc)GetProcAddress(module, "MatFilter_UpdateTextureBit");
		this->exports.MatFilter_UpdateTextureAlphaInfo = (callVoidFunc)GetProcAddress(module, "MatFilter_UpdateTextureAlphaInfo");
		this->exports.MatFilter_OnCreateNewMat = (callVoidFunc)GetProcAddress(module, "MatFilter_OnCreateNewMat");
		this->exports.MatFilter_AddMatInSearchByName = (callVoidFunc)GetProcAddress(module, "MatFilter_AddMatInSearchByName");
		this->exports.MatFilter_AddCurrentFilterIndexToSave = (callVoidFunc)GetProcAddress(module, "MatFilter_AddCurrentFilterIndexToSave");
		this->exports.MatFilter_SetEmptyTexture = (callVoidFunc)GetProcAddress(module, "MatFilter_SetEmptyTexture");
		this->exports.MatFilter_SetTextureBigDontRender = (callVoidFunc)GetProcAddress(module, "MatFilter_SetTextureBigDontRender");

		
		
	}

	zCVob* SpacerApp::GetSelectedVob()
	{
		return this->pickedVob;
	}


	void SpacerApp::ToggleInsertBlocked(bool toggle)
	{
		
		
	}

	void SpacerApp::OnVobMovement(zCVob* vob)
	{
		if (vob)
		{
			
		}
	}
	

	void SpacerApp::SetSelectedVob(zCVob* vob, zSTRING funcName)
	{

		if (GetSelectedTool() == TM_BBOXEDIT)
		{
			return;
		}
		
		// if we deselect vob and we have selected one, remove bbox drawing
		if (pickedVob && !vob)
		{
			pickedVob->SetDrawBBox3D(FALSE);
		}

		pickedVob = vob;

		

		if (vob == NULL)
		{
			HideMobInterHelpVobs();
		}


		if (viewInfo) viewInfo->ClrPrintwin();

		if (isGrattControlActive)
		{
			if (vob)
			{

				ControllerEvents.SelectedVobs.InsertEnd(vob);
				ControllerEvents.MotionMode = zMM_MOVE;
				ControllerEvents.PickMode = zPM_VOBS;

			}
			else
			{
				ControllerEvents.SelectedVobs.Clear();
				ControllerEvents.PickedVob = NULL;
			}
		}
		
		
		if (!dynamic_cast<zCVobWaypoint*>(pickedVob))
		{
			if (theApp.pickedWaypoint) theApp.pickedWaypoint->SetDrawBBox3D(FALSE);
			if (theApp.pickedWaypoint2nd) theApp.pickedWaypoint2nd->SetDrawBBox3D(FALSE);


			pickedWaypoint = NULL;
			pickedWaypoint2nd = NULL;
		}

		if (!selectedWpForCreateIsBlocked)
		{
			selectedWaypointForNet = dynamic_cast<zCVobWaypoint*>(vob);
		}

		if (!s_pLightSphereMesh)
		{
#if ENGINE >= Engine_G2
			s_pLightSphereMesh = zCMesh::Load("SPHERE.3DS", TRUE);
#else
			s_pLightSphereMesh = zCMesh::Load("SPHERE.3DS");
#endif
		}
				

		bool wasVobLightSelected = vobLightSelected != nullptr;
		vobLightSelected = dynamic_cast<zCVobLight*>(pickedVob);

		if (vobLightSelected)
		{
			theApp.UpdateLightPresetView(vobLightSelected->lightData);

			Stack_PushString(vobLightSelected->lightPresetInUse.ToChar());
			Stack_PushString(vobLightSelected->objectName.ToChar());
			(callVoidFunc)GetProcAddress(theApp.module, "OnSelectLightVob")();

			(selectMoversTab)GetProcAddress(theApp.module, "SelectLightTab")();

			if (dynLightCompile)
			{
				int light = theApp.options.GetIntVal("lightCompileType");

				theApp.DoCompileLight(light, 15);
				PlaySoundGame(ToStr "CS_IAI_ME_ME");
			}
		}
		else if (wasVobLightSelected)
		{
			(callVoidFunc)GetProcAddress(theApp.module, "OnDeselectLightVob")();
		}

		if (auto pCam = dynamic_cast<zCCSCamera*>(pickedVob))
		{
			camMan.cur_cam = pCam;
			GetProcAddress(theApp.module, "SelectCameraTab")();

			camMan.OnSelectCameraVob();

			Stack_PushInt(1);
			GetProcAddress(theApp.module, "OnToggleCamera_Interface")();
		}
		else if (auto pKey = dynamic_cast<zCCamTrj_KeyFrame*>(pickedVob))
		{
			if (pKey->cscam)
			{
				camMan.cur_cam = pKey->cscam;
				GetProcAddress(theApp.module, "SelectCameraTab")();

				camMan.OnSelectCameraVob();

				Stack_PushInt(1);
				GetProcAddress(theApp.module, "OnToggleCamera_Interface")();
			}
			
		}
		else if (pickedVob == NULL)
		{
			if (camMan.cur_cam)
			{
				camMan.cur_cam->SetDrawEnabled(FALSE);
				camMan.cur_cam = NULL;
			}
			else
			{
				//cmd << "================ NO CAM 1" << endl;
			}
			
			//cmd << "no pick camera, clear" << endl;

			if (!camMan.blockUpdateCamWindow)
			{
				GetProcAddress(theApp.module, "OnCameraClear_Interface")();
			}
			
		}
		else
		{
			if (camMan.cur_cam)
			{
				camMan.cur_cam->SetDrawEnabled(FALSE);
				camMan.cur_cam = NULL;
			}
			else
			{
				//cmd << "================ NO CAM  2" << endl;
			}
			
			GetProcAddress(theApp.module, "OnCameraClear_Interface")();

			Stack_PushInt(0);
			GetProcAddress(theApp.module, "OnToggleCamera_Interface")();
			
		}

		pickedWaypoint = dynamic_cast<zCVobWaypoint*>(pickedVob);

		moverVob = dynamic_cast<zCMover*>(vob);
		triggerVob = dynamic_cast<zCTrigger*>(vob);
		triggerBaseVob = dynamic_cast<zCTriggerBase*>(vob);


		if (options.GetIntVal("selectVobTab") && (dynamic_cast<zCVobWaypoint*>(pickedVob) || dynamic_cast<zCWaypoint*>(pickedVob) || dynamic_cast<zCVobSpot*>(pickedVob)))
		{
			//cmd << "Select ok " << endl;

			(selectMoversTab)GetProcAddress(theApp.module, "SelectWPTab")();
		}

		SetMover();


		CALL_OnSelectVob(vob);


	}



	bool SpacerApp::GameFocused()
	{
		if (GetForegroundWindow() == hWndApp || GetForegroundWindow() == theApp.mainWin)
		{
			return true;
		}

		return false;
	}

	void SpacerApp::ToggleWindowsVisible()
	{
		hideWindows = !hideWindows;
		hideWindowsForce = hideWindows;
		hideWindows ? (voidFuncPointer)GetProcAddress(theApp.module, "HideWindows")() : (voidFuncPointer)GetProcAddress(theApp.module, "ShowWindows")();
	}

	void SpacerApp::SetHoldTime(int enabled)
	{
		holdTime = enabled;
	}

	zCWorld* SpacerApp::GetWorld(zBOOL getEmptyWorldToo)
	{
		if (!ogame)				return 0;

		zCWorld* world = (zCWorld*)(ogame->GetWorld());

		if (getEmptyWorldToo || world->globalVobTree.GetFirstChild() != 0) return world;

		return 0;
	}

	bool SpacerApp::IsAWorldLoaded()
	{
		zCWorld* world = GetWorld(TRUE);
		return (world && world->globalVobTree.GetFirstChild() != 0);
	}

	void SpacerApp::Reset()
	{
		Selector.Reset();
		sidesInit = false;

		if (g_bIsPlayingGame)
		{
			theApp.ToggleGame();
			
		}
		
		updateMatrix.ResetMatrixUpdate();

		RenderDX11_RemoveAmbientLight();

		debug.CleanLines();

		timeNotSaved = 0;

		SetChangesWereMade(false);

		compareDynList.DeleteList();
		compareVobsAll.DeleteList();
		theApp.compareCatalogVisualsMap.clear();


		pickedVob = NULL;
		vobToCopy = NULL;
		globalParent = NULL;
		pickedWaypoint2nd = NULL;
		foundBadVisualNoExist = false;

		pickedWaypoint = NULL;
		selectedWaypointForNet = NULL;
		currentVobRender = NULL;
		currenItemRender = NULL;

		current_object = NULL;
		treeToCopy = NULL;
		
		RemoveMobInterHelpVobs();
		ClearBboxDecalReset();

		if (GetSelectedTool() == TM_BBOXEDIT)
		{
			SetSelectedTool(TM_TRANSLATE);
		}

		
		if (theApp.floorVob)
		{
			ogame->GetWorld()->RemoveVob(theApp.floorVob);
			zRELEASE(theApp.floorVob);
			theApp.floorVob = NULL;
		}

		if (bboxMaxsVob)
		{
			ogame->GetWorld()->RemoveVob(bboxMaxsVob);
			zRELEASE(bboxMaxsVob);
			bboxMaxsVob = NULL;
		}
		
		if (bboxMinsVob)
		{
			ogame->GetWorld()->RemoveVob(bboxMinsVob);
			zRELEASE(bboxMinsVob);
			bboxMinsVob = NULL;
		}

		useSortPolys = true;

		AddVobToRender("", false);


		//ClearLeakPolys();

		if (IsAWorldLoaded())
		{
			pfxManager.RemovePFX();
			if (ogame->GetWorld()) ogame->GetWorld()->DisposeWorld();
		}


		if (viewInfo)
		{
			viewInfo->ClrPrintwin();
		}

		if (zmusic) zmusic->Stop();
		if (zsound) zsound->StopAllSounds();
		zinput->ClearKeyBuffer();
		mm.CleanSelection();
		mm.pMaterialsMap.Clear();
		mm.UV_FindErrors_ClearAll();

		isMerged = false;
		isMesh = false;
		levelReady = false;
		treeIsReady = false;
		firstTimeZenSaved = false;
		showAfterWorldCompileMessage = false;
		theApp.ClearRespList();
		globalParent = NULL;
		camMan.Reset();
		itemsLocator.Reset();
		restorator.Reset();
		nograss.Clear();

		mf.Reset();

		//autosave timer reset
		mainTimer[TIMER_ID_AUTOSAVE].ResetTime();
		timerAutoSave = 0;

		(callVoidFunc)GetProcAddress(theApp.module, "ClearAllEntries")();

		if (ogame->GetWorld() && ogame->GetWorld()->GetBspTree())
		{
			//ogame->GetWorld()->GetBspTree()->m_bRenderedFirstTime = TRUE;
			//MessageBox(0, "First", 0, 0);
		}

		if (auto sym = parser->GetSymbol("RX_IsSpacetNet"))
		{
			parser->SetScriptInt("RX_IsSpacetNet", 1);
		}
	}

	void SpacerApp::CallUIAction(SpacerNetInterfaceAction action)
	{
		static auto callUIFunc = (callIntFunc)GetProcAddress(theApp.module, "CallUIAction");

		callUIFunc((int)action);
	}
	void SpacerApp::SpecialWindowsKeys()
	{
		if (!spacerWasInit || g_bIsPlayingGame)
		{
			return;
		}

		//cmd << inputKey << endl;

		if (keys.KeyPressed("FASTKEY_OPEN_ZEN", true))
		{
			CallUIAction(SPACER_UI_ACTION_OPEN_ZEN);
		}

		if (keys.KeyPressed("FASTKEY_OPEN_MESH", true))
		{
			CallUIAction(SPACER_UI_ACTION_OPEN_MESH);
		}
	}
	void SpacerApp::Loop()
	{
		isGrattControlActive = theApp.options.GetIntVal("bToggleNewController");
		

		if (ogame && ogame->GetWorld() && ogame->GetCamera() && !isExit && !g_bIsPlayingGame)
		{
			

            if (GetPickMode() == SWM_MULTISELECT) {
                if (GetSelectedVob()) SetSelectedVob(NULL);
                ControllerEvents.SelectedVobs.Clear();
                ControllerEvents.PickedVob = NULL;
                ControllerEvents.PickMode = zPM_DISABLED;
                ControllerEvents.MotionMode = zMM_NONE;
                ControllerEvents.CameraMoving = zCM_DISABLED;
                if (GameFocused() && !Selector.InputBlocked()) CameraMoving();
                Selector.ManageKeys();
                return;
            }
            Selector.InvalidateUndo(); // Other editing modes must not undo stale group snapshots.
			if (GameFocused())
			{
				if (isGrattControlActive)
				{
					ControllerEvents.CameraMoving = zCM_ENABLED;
					UpdateGrattController();

					ManagerGrattController();
				}
				else
				{
					if (zinput->GetMouseButtonPressedLeft())
					{
						auto pickMode = theApp.GetPickMode();

						if (pickMode == SWM_VOBS)
						{
							if (mm.IsMaterialSelected())
							{
								//print.PrintRed("CLEAN");
								mm.CleanSelection();
								//(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
							}

							theApp.PickVob();
							zinput->ClearKey(MOUSE_LEFT);
							ClearLMB();
						}
						else if (pickMode == SWM_MATERIALS)
						{
							theApp.PickMaterial();
							zinput->ClearKey(MOUSE_LEFT);
							ClearLMB();
						}
					}

					ControllerEvents.CameraMoving = zCM_DISABLED;
					ControllerEvents.SelectedVobs.Clear();
					ControllerEvents.PickedVob = NULL;

					CameraMoving();

				
					
					BoxMoving();
	
					
					VobMoving();
					
				}

			}

			VobKeys();
			

		}
	}

	inline bool CheckDx11() {

		HMODULE ddraw = GetModuleHandle("ddraw.dll");
		HMODULE g2a = GetModuleHandle("g2a.dll");
		HMODULE g2a_avx2 = GetModuleHandle("g2a_avx2.dll");


		bool result =

			(ddraw != Null && GetProcAddress(ddraw, "GDX_AddPointLocator"))
			|| (g2a != Null && GetProcAddress(g2a, "GDX_AddPointLocator"))
			|| (g2a_avx2 != Null && GetProcAddress(g2a_avx2, "GDX_AddPointLocator"))

			;

		return result;

	}

	bool SpacerApp::IsDx11Active()
	{
		static bool initCheck = false;
		static bool isEnabled = false;

		if (!initCheck)
		{
			initCheck = true;
			isEnabled = CheckDx11();
		}
			
		return isEnabled;
	}

	void SpacerApp::RenderDx11_Pivot(zCVob* vob)
	{
		if (!vob || vob->CastTo<zCVobSpot>())
		{
			return;
		}

		zVEC3 pos = vob->GetPositionWorld() + zVEC3(0, 0, 0);
		int 	size = 50;
		static zCOLOR colUp = zCOLOR(229, 223, 45); //255 255 255
		static zCOLOR colAt = zCOLOR(255, 0, 0);
		static zCOLOR colRight = zCOLOR(0, 255, 0);


		zlineCache->Line3D(pos, pos + vob->GetUpVectorWorld()	* size, colUp, FALSE);
		zlineCache->Line3D(pos, pos + vob->GetAtVectorWorld()	* size, colAt, FALSE);
		zlineCache->Line3D(pos, pos + vob->GetRightVectorWorld()* size, colRight, FALSE);
	}

	void SpacerApp::RenderDx11_Bbox(zCVob* vob)
	{
		static zCOLOR colUp = zCOLOR(229, 223, 45);
		static zCOLOR colUpFP = zCOLOR(0, 57, 229);
		static zCOLOR colAt = zCOLOR(255, 0, 0);
		static zCOLOR colRight = zCOLOR(0, 255, 0);
		zREAL size = 0.0f;

		if (!vob) return;

		zCOLOR color = GFX_RED;

		zPOINT3 wsPoint1, csPoint1;
		zPOINT2 ssPoint1;

		viewInfo->ClrPrintwin();

		screen->RemoveItem(viewInfo);

		if (dynamic_cast<zCVobWaypoint*>(vob) || dynamic_cast<zCWaypoint*>(vob))
		{
			/*

			zTBBox3D BBox;
			BBox.mins = zVEC3(-100, -100, -100);
			BBox.maxs = zVEC3(+100, +100, +100);
			BBox.Translate(vob->GetPositionWorld());
			vob->SetBBox3DWorld(BBox);
			*/
			size = 50;
			zVEC3 pos = vob->GetPositionWorld() + zVEC3(0, 0, 0);

			zlineCache->Line3D(pos, pos + vob->GetUpVectorWorld()	* size, colUp, 1);
			zlineCache->Line3D(pos, pos + vob->GetAtVectorWorld()	* size, colAt, 1);
			zlineCache->Line3D(pos, pos + vob->GetRightVectorWorld()* size, colRight, 1);

			zVEC3 textPos = vob->GetPositionWorld() + vob->GetAtVectorWorld() * size + zVEC3(0, 10, 0);
			zCCamera* cam = ogame->GetCamera();
			zVEC3 viewPos = cam->GetTransform(zTCamTrafoType::zCAM_TRAFO_VIEW) * textPos;
			int x, y;
			cam->Project(&viewPos, x, y);

			if (viewPos[2] > cam->nearClipZ) {
				int px = viewInfo->anx(x);
				int py = viewInfo->any(y);

				viewInfo->SetFontColor(zCOLOR(229, 135, 27));
				viewInfo->Print(px, py, vob->GetVobName());
				viewInfo->Blit();
				screen->InsertItem(viewInfo);
			}
		}
		else if (auto spot = dynamic_cast<zCVobSpot*>(vob))
		{
			/*
			const zREAL FPBOX_DIMENSION = 50;
			zTBBox3D fpBox;

			fpBox.maxs = fpBox.mins = spot->GetPositionWorld();
			fpBox.maxs[0] += FPBOX_DIMENSION; fpBox.maxs[1] += FPBOX_DIMENSION * 2; fpBox.maxs[2] += FPBOX_DIMENSION;
			fpBox.mins[0] -= FPBOX_DIMENSION; fpBox.mins[1] -= FPBOX_DIMENSION * 2; fpBox.mins[2] -= FPBOX_DIMENSION;
			fpBox.Translate(spot->GetPositionWorld());
			spot->SetBBox3DWorld(fpBox);
			*/
			/*
			zTBBox3D BBox;
			BBox.mins = zVEC3(-100, -100, -100);
			BBox.maxs = zVEC3(+100, +100, +100);
			BBox.Translate(vob->GetPositionWorld());
			vob->SetBBox3DWorld(BBox);
			*/

			size = 70;

			zVEC3 pos = vob->GetPositionWorld() + vob->GetAtVectorWorld() * 10 + vob->GetUpVectorWorld() * 15;

			zlineCache->Line3D(pos, pos + vob->GetUpVectorWorld()	* size, colUp, 1);
			zlineCache->Line3D(pos, pos + vob->GetAtVectorWorld()	* size, colAt, 1);
			zlineCache->Line3D(pos, pos + vob->GetRightVectorWorld()* size, colRight, 1);


			zlineCache->Line3D(pos + zVEC3(1, 0, 0), pos + vob->GetUpVectorWorld()	* size, colUpFP, 1);
			zlineCache->Line3D(pos + zVEC3(0, 1, 0), pos + vob->GetAtVectorWorld()	* size, colAt, 1);
			zlineCache->Line3D(pos + zVEC3(0, 1, 0), pos + vob->GetRightVectorWorld()* size, colRight, 1);



			zVEC3 textPos = spot->GetPositionWorld() + vob->GetAtVectorWorld() * size + zVEC3(0, 10, 0);
			zCCamera* cam = ogame->GetCamera();
			zVEC3 viewPos = cam->GetTransform(zTCamTrafoType::zCAM_TRAFO_VIEW) * textPos;
			int x, y;
			cam->Project(&viewPos, x, y);

			if (viewPos[2] > cam->nearClipZ) {
				int px = viewInfo->anx(x);
				int py = viewInfo->any(y);

				viewInfo->SetFontColor(zCOLOR(229, 135, 27));
				viewInfo->Print(px, py, spot->GetVobName());
				viewInfo->Blit();
				screen->InsertItem(viewInfo);
			}
		}
		
		// dx11 PFX recalc bbox
		/*static int timerVisualPfx = 0;
		timerVisualPfx += ztimer->frameTimeFloat;

		if (timerVisualPfx >= 1000)
		{
			timerVisualPfx = 0;

			if (vob->visual)
			{
				zCParticleFX* pfx = dynamic_cast<zCParticleFX*>(vob->visual);

				if (pfx)
				{
					
				}
			}
		}*/

		

		vob->bbox3D.Draw(color);
	}

	void SpacerApp::RenderDX11_AmbientLight()
	{
		if (g_bIsPlayingGame || !ogame || !IsAWorldLoaded() || !ogame->GetCameraVob())
		{
			return;
		}

		int range = playerLightInt;

		if ((range == 0 || !options.GetIntVal("bShowAmbientLightDx11")) && pLightDx11)
		{
			RenderDX11_RemoveAmbientLight();
			return;
		}

		if (!pLightDx11 && range == 0)
		{
			return;
		}

		if (!options.GetIntVal("bShowAmbientLightDx11"))
		{
			return;
		}
		

		if (!pLightDx11)
		{
			pLightDx11 = new zCVobLight();
#if ENGINE >= Engine_G2
			pLightDx11->lightData.m_bCanMove = true;
#endif
			pLightDx11->SetRange(range, 1);
			pLightDx11->lightData.lightColor.SetRGB(255, 255, 255);
			pLightDx11->lightData.isStatic = FALSE;
			pLightDx11->lightData.isTurnedOn = TRUE;
			pLightDx11->dontWriteIntoArchive = TRUE;//
			pLightDx11->SetCollDet(FALSE);
			pLightDx11->ignoredByTraceRay = TRUE;
			ogame->GetWorld()->AddVob(pLightDx11);
		}



		auto camPos = ogame->GetCameraVob()->GetPositionWorld();
		auto camDir = ogame->GetCameraVob()->GetAtVectorWorld();

		if (pLightDx11->lightData.range != range)
		{
			pLightDx11->SetRange(range, 1);
			ogame->GetCameraVob()->SetPositionWorld(ogame->GetCameraVob()->GetPositionWorld());
		}
		
		pLightDx11->SetPositionWorld(camPos + ogame->GetCameraVob()->GetUpVectorWorld() * 50);

		
	}

	void SpacerApp::RenderDX11_RemoveAmbientLight()
	{
		if (pLightDx11)
		{
			pLightDx11->RemoveVobFromWorld();

			zRELEASE(pLightDx11);
		}
	}

	void SpacerApp::RenderSelectedVobBbox()
	{
		if (!IsDx11Active())
		{
			return;
		}

		
		auto vob = GetSelectedVob();

		RenderDx11_Bbox(vob);
		RenderDx11_Pivot(vob);
		RenderDX11_AmbientLight();


		if (pickedWaypoint2nd)
		{
			//print.PrintRed("pickedWaypoint2nd");
			static bool		blinkDrawIt = true;
			static zDWORD	lastBlinkToggle = 0;
			zREAL	timeValue = ztimer->totalTimeFloat;
			zDWORD	now = int(timeValue / 250);
			if (now != lastBlinkToggle)
			{
				blinkDrawIt = !blinkDrawIt;
				lastBlinkToggle = now;
			}

			if (blinkDrawIt)
			{
				RenderDx11_Pivot(pickedWaypoint2nd);
			}
		}

		if (theApp.options.GetIntVal("showInvisibleVobs"))
		{
			int bBoxSize = 5000;
			zCArray<zCVob*> baseVobList;
			zTBBox3D box;
			zVEC3 posToPlace = ogame->GetCameraVob()->GetPositionWorld();
			auto camVob = ogame->GetCamera()->GetVob();

			box.maxs = posToPlace + zVEC3(bBoxSize, bBoxSize, bBoxSize);
			box.mins = posToPlace - zVEC3(bBoxSize, bBoxSize, bBoxSize);
			ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);


			for (int i = 0; i < baseVobList.GetNumInList(); i++) {

				zCVob* vob = baseVobList[i];

				if (vob &&
					(vob != ogame->GetCameraVob()
						&& !vob->GetShowVisual() && vob->GetVisual()
						&& !dynamic_cast<zCVobLight*>(vob)
						&& !dynamic_cast<zCVobLevelCompo*>(vob)
						&& !dynamic_cast<zCZone*>(vob)
						&& vob != theApp.currentVobRender
						&& vob != pfxManager.testVob

						)
					)
				{
					vob->bbox3D.Draw(GFX_GREEN);
				}
			}
		}

	}

    bool MultiSelect::InputBlocked() {
        // Main-window focus also includes edit controls, so ask the actual interface.
        auto blocked = (int(__cdecl*)())GetProcAddress(theApp.module, "IsMultiSelectionInputBlocked");
        return !blocked || blocked() != 0;
    }

	void SpacerApp::UpdateGrattController()
	{
		theApp.TryPickMouse();

		float ax = screen->anx(pickTryEntry.ax);
		float ay = screen->any(pickTryEntry.ay);

		//print.PrintRed(Z ax + " " + Z ay);

		ControllerEvents.CursorPosition = zVEC2(ax, ay);
		ControllerEvents.PickedVob = pickedVob;
        ControllerEvents.PickMode = GetPickMode() == SWM_VOBS ? zPM_VOBS : zPM_POLYS;


	}

	SpacerWorkMode SpacerApp::GetPickMode()
	{
		return (SpacerWorkMode)theApp.options.GetIntVal("bToggleWorkMode");
	}

	void SpacerApp::ManagerGrattController()
	{
		static uint lastClickTime = Invalid;
		static bool leftMouse = false;

		bool doubleClick = false;

		if (zinput->GetMouseButtonToggledLeft()) {
			uint clickTime = Timer::GetTime();

			if (clickTime - lastClickTime < 250)
				doubleClick = true;

			lastClickTime = clickTime;
		}

		bool leftMousePressed = zinput->GetMouseButtonPressedLeft();


		if (!pickedVob)
		{
			if (leftMousePressed)
			{
				auto pickMode = theApp.GetPickMode();

				if (pickMode == SWM_VOBS)
				{
					theApp.PickVob();
				}
				else if (pickMode == SWM_MATERIALS)
				{
					theApp.PickMaterial();
				}

				zinput->ClearKey(MOUSE_LEFT);
				ClearLMB();

			}
		}
		else
		{
			if (leftMousePressed)
			{
				if (!leftMouse && zinput->KeyPressed(KEY_LSHIFT))
				{
					if (!dynamic_cast<zCVobLevelCompo*>(theApp.pickedVob))
					{
						theApp.vobToCopy = theApp.pickedVob;
						theApp.isVobParentChange = false;
						
			
						SetSelectedVob(NULL);

						isNextCopyVobInsertNear = true;
						HandleInsertVobCopy(NULL);
						isNextCopyVobInsertNear = false;
						leftMouse = true;
					}

				}
			}
			else
			{
				leftMouse = false;
			}

			if (doubleClick)
			{
				doubleClick = false;

				if (theApp.pickedVob) theApp.pickedVob->drawBBox3D = false;

				SetSelectedVob(NULL);
				zinput->ClearKey(MOUSE_LEFT);
				ClearLMB();

			}
		}
	}

	void SpacerApp::RemoveMobInterHelpVobs()
	{

		for (int i = 0; i < mobInterSlotsVobs.GetNumInList(); i++)
		{
			auto pVob = mobInterSlotsVobs.GetSafe(i);

			if (pVob)
			{
				pVob->RemoveVobFromWorld();
				zRELEASE(pVob);
			}
		}
		

		mobInterSlotsVobs.DeleteList();
	}

	void SpacerApp::HideMobInterHelpVobs()
	{
		for (int i = 0; i < mobInterSlotsVobs.GetNumInList(); i++)
		{
			auto pVob = mobInterSlotsVobs.GetSafe(i);

			if (pVob)
			{
				pVob->SetPositionWorld(zVEC3(0, 0, 0));
				pVob->SetShowVisual(FALSE);
			}
		}
	}


	
	

	void SpacerApp::PreRender()
	{

		if (mainTimer[TIMER_ID_CHECK_NOSAVE_TIME].Await(1000))
		{
			if (options.GetIntVal("warnLastSaveMsg") && GetChangesWereMade())
			{


				timeNotSaved += 1;

				int INTERVAL_MINUTES = options.GetIntVal("remindSaveTime");
				zClamp(INTERVAL_MINUTES, 1, 60);

				const int TICKS_PER_MINUTE = 60;

				if (timeNotSaved % (INTERVAL_MINUTES * TICKS_PER_MINUTE) == 0)
				{

					//cmd << "###############" << endl;

					auto textOriginal = GetLang("MSG_NOT_SAVED_WARN");
					int minutes = timeNotSaved / TICKS_PER_MINUTE;

					std::string textInsert = textOriginal.ToChar();

					size_t pos = textInsert.find("{0}");
					if (pos != std::string::npos) {
						textInsert.replace(pos, 3, std::to_string(minutes));
					}

					CString textFinal = textInsert.c_str();

					print.PrintRed(textFinal, 10);
					PrintInfoWinMessage(textFinal);
				}
			}
		}


		if (g_bIsPlayingGame)
		{
			return;
		}


		if (pickedWaypoint2nd && !IsDx11Active())
		{
			//print.PrintRed("pickedWaypoint2nd");
			static bool		blinkDrawIt = true;
			static zDWORD	lastBlinkToggle = 0;
			zREAL	timeValue = ztimer->totalTimeFloat;
			zDWORD	now = int(timeValue / 250);
			if (now != lastBlinkToggle)
			{
				blinkDrawIt = !blinkDrawIt;
				lastBlinkToggle = now;
			}

			pickedWaypoint2nd->SetDrawBBox3D(blinkDrawIt);
		}


		pickedVobBBoxMode = pickedVob && pickedVob->drawBBox3D;

		if (pickedVob)
		{
			if (!pickedVob->GetEM(0)->GetCutsceneMode())
			{
				pickedVob->SetDrawBBox3D(TRUE);
			}

			if (mainTimer[TIMER_ID_PFX_UPDATE_BBOX].Await(300))
			{
				UpdatePfxBbox(pickedVob);
			}
		}

		

		ClearBboxDecal();
		BBoxDecal_Render();

		if (IsDx11Active())
		{
			VobTypeHighLight_Loop();
		}

		
		RenderSelectedVobBbox();



	}

	void SpacerApp::AfterRender()
	{
		if (g_bIsPlayingGame)
		{
			return;
		}

		if (pickedVob) pickedVob->SetDrawBBox3D(pickedVobBBoxMode);
		if (pickedWaypoint2nd) pickedWaypoint2nd->SetDrawBBox3D(FALSE);


		zCVob*			refVob = 0;
		zCList<zCVob>*	vobList = 0;
		// Targets
		vobList = &targetVobList;
		refVob = pickedVob;
		if (vobList && refVob)
		{
			for (int i = 0; i < vobList->GetNumInList(); i++)
			{
				//DrawLine(ogame->GetCamera(), refVob, vobList->Get(i), GFX_BLUE);
				zlineCache->Line3D(refVob->GetPositionWorld(), vobList->Get(i)->GetPositionWorld(), GFX_BLUE, FALSE);
			}
		}
		// Sources
		vobList = &sourceVobList;
		refVob = pickedVob;
		if (vobList && refVob)
		{
			for (int i = 0; i < vobList->GetNumInList(); i++)
			{
				//DrawLine(ogame->GetCamera(), refVob, vobList->Get(i), GFX_RED);
				zlineCache->Line3D(refVob->GetPositionWorld(), vobList->Get(i)->GetPositionWorld(), GFX_RED, FALSE);
			}
		}

	}

	void SpacerApp::PickMaterial()
	{
		if (!theApp.TryPickMouse() || camMan.cameraRun || GetSelectedTool() == TM_BBOXEDIT)
		{
			return;
		}

		mm.OnPick(pickTryEntry.ax, pickTryEntry.ay);
	}

	zVEC2 SpacerApp::GetMousePosVirt()
	{
		POINT  cur;
		_GetCursorPos(&cur);

		RECT rect;
		GetWindowRect(hWndApp, &rect);

		float rw = rect.right - rect.left;
		float rh = rect.bottom - rect.top;


		float ax = (float)cur.x / rw * (float)zrenderer->vid_xdim;
		float ay = (float)cur.y / rh * (float)zrenderer->vid_ydim;


		ax = screen->anx(ax);
		ay = screen->any(ay);

		zVEC2 result;


		result.n[0] = ax;
		result.n[1] = ay;

		//print.PrintRed(Z ax + " " + Z ay);

		return result;
	}

	// Mouse try pick on scene
	bool SpacerApp::TryPickMouse()
	{
		POINT  cur;
		_GetCursorPos(&cur);

		RECT rect;
		GetWindowRect(hWndApp, &rect);

		float rw = rect.right - rect.left;
		float rh = rect.bottom - rect.top;


		float ax = (float)cur.x / rw * (float)zrenderer->vid_xdim;
		float ay = (float)cur.y / rh * (float)zrenderer->vid_ydim;

		pickTryEntry.allowed = true;
		pickTryEntry.ax = ax;
		pickTryEntry.ay = ay;

		if (pickTryEntry.ay <= 0) pickTryEntry.allowed = false;

		static auto checkInterfaceBlock = (intFuncPointer)GetProcAddress(theApp.module, "IsClickBlocked");


		if (checkInterfaceBlock())
		{
			pickTryEntry.allowed = false;
		}

		//cmd << "Allowed: " << pickTryEntry.allowed  << endl;

		//print.PrintRed(Z ax + " " + Z ay + " " + Z pickTryEntry.allowed);

		return pickTryEntry.allowed;
	}
	
	struct PickVobStruct
	{
		zCVob* vob;
		zVEC3 interPos;
	};
	zBOOL SpacerApp::PickSceneNew(zCCamera& cam, int xscr, int yscr, zREAL rayLength)
	{
		zCWorld* wld = ogame->GetWorld();

		if (!wld) return FALSE;

		const zVALUE RAY_DIST = 600000.0F;

		cam.Activate();	

		zPOINT3 ray00, ray, p;

		cam.camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = RAY_DIST;
		cam.BackProject(xscr, yscr, p);				
		p = cam.camMatrixInv * p;					
		ray = p - ray00;

		if (rayLength>0)
		{
			ray.Normalize();
			ray *= rayLength;
		};

		wld->traceRayReport.Clear();
		wld->traceRayIgnoreVobFlag = TRUE;

		int	traceFlags = zTRACERAY_STAT_POLY |
			zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		zBOOL hit = wld->TraceRayNearestHit(ray00, ray, (zCVob*)0, traceFlags);
		wld->traceRayIgnoreVobFlag = FALSE;




		zCArray <PickVobStruct*> searchList;

		int bBoxSize = 3000;
		int radius_sp = 700;
		zCArray<zCVob*> baseVobList;
		zTBBox3D box;
		zVEC3 posToPlace = ogame->GetCameraVob()->GetPositionWorld();
		auto camVob = ogame->GetCamera()->GetVob();

		box.maxs = posToPlace + zVEC3(bBoxSize, bBoxSize, bBoxSize);
		box.mins = posToPlace - zVEC3(bBoxSize, bBoxSize, bBoxSize);
		ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);

		int showHelpVobs = theApp.options.GetIntVal("showHelpVobs");


		for (int i = 0; i < baseVobList.GetNumInList(); i++) {

			zCVob* vob = baseVobList[i];

			if (vob &&
				(		vob != ogame->GetCameraVob()
					&& !dynamic_cast<zCVobLight*>(vob)
					&& ! dynamic_cast<zCVobLevelCompo*>(vob)
					&& ! dynamic_cast<zCZone*>(vob)
					&& ! (vob->GetVisual() && (vob->GetVisual()->GetVisualName().Contains(".pfx") || vob->GetVisual()->GetVisualName().Contains(".PFX")))
					&& vob != theApp.currentVobRender
					&& vob != pfxManager.testVob
				)
			)
			{

				if (!showHelpVobs && (dynamic_cast<zCVobSpot*>(vob) || dynamic_cast<zCVobWaypoint*>(vob)))
				{
					continue;
				}

				zVEC3 sphInt = IsSphIntersect(camVob->GetPositionWorld(), vob->GetPositionWorld(), ray, radius_sp);

				//if (sphInt != NULL)
				{
					auto entry = new PickVobStruct();

					entry->vob = vob;
					entry->interPos = sphInt;

					searchList.InsertEnd(entry);
				}

				
			}
		}



		
		if (hit)
		{
			cmd << "Inter point found" << endl;
		}
		else
		{
			cmd << "Inter point NOT FOUND" << endl;
		}

		int i_num = 0;
		int dist = 10e9;

		if (hit)
		{
			for (int i = 0; i < searchList.GetNumInList(); i++)
			{
				auto entry = searchList[i];
				auto vob = entry->vob;

				/*
				if (vob->GetVisual())
				{
				cmd << vob->GetVobName() << " Visual: " << vob->GetVisual()->GetVisualName() << endl;
				}
				else
				{
				cmd << vob->GetVobName() << " No visual:" << endl;
				}
				*/

				int cur_dist = vob->GetPositionWorld().Distance(wld->traceRayReport.foundIntersection);

				if (cur_dist < dist)
				{
					dist = cur_dist;
					i_num = i;
				}


			}
		}

		cmd << "Distance: " << dist << endl;

		wld->traceRayReport.Clear();

		if (searchList.GetNumInList() > 0)
		{
			wld->traceRayReport.foundVob = searchList[i_num]->vob;
		}

		
		searchList.DeleteListDatas();

		return true;
	}


	void SpacerApp::PickVobInvisible(zVEC3 start, zVEC3 ray)
	{
		//cmd << start.ToString() << " ; " << ray.ToString() << endl;

		zCVob* pFoundVob = NULL;

		zTBBox3D box;

		zCVob* camVob = ogame->GetCamera()->connectedVob;
		zCCamera* cam = ogame->GetCamera();
		zVEC3 currentPos = camVob->GetPositionWorld();
		zCArray<zCVob*> baseVobList;
		zCArray<zCVob*> resVobList;
		zCArray<zCVob*> resultVobList;
		int bBoxSize = 1000;
		int radius_sp = 220;
		zCVob* tryVob = NULL;
		int dist = 10e9;
		int stepDist = 25;
		bool flagExit = false;

		ogame->GetWorld()->traceRayReport.Clear();


		box.maxs = camVob->GetPositionWorld() + zVEC3(bBoxSize, bBoxSize, bBoxSize);
		box.mins = camVob->GetPositionWorld() - zVEC3(bBoxSize, bBoxSize, bBoxSize);
		ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);

		for (int i = 0; i < baseVobList.GetNumInList(); i++) {


			zCVob* vob = baseVobList[i];

			if (vob
				&& vob != camVob
				&& vob->GetVisual()
				&& !vob->GetShowVisual()
				&& vob != currentVobRender
				&& vob != pfxManager.testVob
				&& vob != currenItemRender
				&& vob != bboxMaxsVob
				&& vob != bboxMinsVob
				&& vob != floorVob
				&& !dynamic_cast<zCVobLight*>(vob)
				&& !dynamic_cast<zCVobLevelCompo*>(vob)
				&& !dynamic_cast<zCZone*>(vob)
				&& !IsSpacerVob(vob)
				)
			{
				float m1, m2;

				if (vob->bbox3D.IsIntersecting(camVob->GetPositionWorld(), ray, m1, m2))
				{
					resVobList.Insert(vob);
				}

			}
		}

		//cmd << "Intersect count: " << resVobList.GetNumInList() << endl;

		int i_num = 0;

		for (int i = 0; i < resVobList.GetNumInList(); i++)
		{
			int cur_dist = Dist(camVob, resVobList[i]);

			if (cur_dist < dist)
			{
				dist = cur_dist;
				i_num = i;
			}


		}

		if (resVobList.GetNumInList() > 0)
		{
			pFoundVob = resVobList[i_num];
		}

		ogame->GetWorld()->traceRayReport.foundVob = pFoundVob;
		ogame->GetWorld()->traceRayReport.foundHit = TRUE;
	}

	void SpacerApp::PickVobFilter()
	{
		auto cam = ogame->GetCamera();
		float rayLength = -1;
		auto world = ogame->GetWorld();

		const zVALUE RAY_DIST = 60000.0f;

		cam->Activate();						

		zPOINT3 ray00, ray, p;

		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = RAY_DIST;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		if (rayLength>0)
		{
			ray.Normalize();
			ray *= rayLength;
		};

		world->traceRayReport.Clear();
		world->traceRayIgnoreVobFlag = TRUE;
		int	traceFlags = zTRACERAY_STAT_POLY | zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		//const 
		//world->traceRayIgnoreVobFlag = FALSE;

		zCArray<zCVob*> ignoreList;

		while (true)
		{
			zBOOL hit = world->TraceRayNearestHit(ray00, ray, &ignoreList, traceFlags);


			auto pFoundVob = world->traceRayReport.foundVob;

			//only invisible vobs
			if (filterPickVobIndex == 11)
			{
				PickVobInvisible(ray00, ray);
				break;
			}

			if (!pFoundVob)
			{
				break;
			}

		
			if (pFoundVob)
			{
				if (IsSpacerVob(pFoundVob))
				{
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				//oCItem
				if (filterPickVobIndex == 1)
				{
					if (auto pItem = pFoundVob->CastTo<oCItem>())
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// wp & fp
				else if (filterPickVobIndex == 2)
				{
					auto pTryVob = pFoundVob->CastTo<zCVobSpot>();
					auto pTryVob2 = pFoundVob->CastTo<zCVobWaypoint>();

					if (pTryVob || pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// wp
				else if (filterPickVobIndex == 3)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobWaypoint>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//fp
				else if (filterPickVobIndex == 4)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobSpot>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//oCMob
				else if (filterPickVobIndex == 5)
				{
					auto pTryVob2 = pFoundVob->CastTo<oCMOB>();

					if (pTryVob2)
					{
						//print.PrintRed("oCMOb found");
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//ignore no coll
				else if (filterPickVobIndex == 6)
				{

					if (pFoundVob->GetCollDetDyn())
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//trigger
				else if (filterPickVobIndex == 7)
				{
					auto pTryVob2 = pFoundVob->CastTo<oCMobInter>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				//light
				else if (filterPickVobIndex == 8)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobLight>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				// zCVobSound
				else if (filterPickVobIndex == 9)
				{
					auto pTryVob2 = pFoundVob->CastTo<zCVobSound>();

					if (pTryVob2)
					{
						break;
					}
					else
					{
						ignoreList.InsertEnd(pFoundVob);
					}
				}
				else if (filterPickVobIndex == 10)
				{
					zCVisual* visual = pFoundVob->GetVisual();

					if (visual && (visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1))
					{
						ignoreList.InsertEnd(pFoundVob);
					}
					else
					{
						break;
					}
				}
				else if (filterPickVobIndex == 12)
				{
					if (zCVisual* visual = pFoundVob->GetVisual())
					{
						if (visual->CastTo<zCDecal>())
						{
							ignoreList.InsertEnd(pFoundVob);
						}
						else
						{
							break;
						}
					}
					else
					{
						break;
					}
				}
				else if (filterPickVobIndex == 13)
				{

					if (zCVisual* visual = pFoundVob->GetVisual())
					{
						if (visual->CastTo<zCDecal>() || visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1)
						{
							ignoreList.InsertEnd(pFoundVob);
						}
						else
						{
							break;
						}
					}
					else
					{
						break;
					}
				}
			}

		}


		//return hit;
	}

	zCVob* SpacerApp::TrySpherePick()
	{
		zCVob* pFoundVob = NULL;

		zTBBox3D box;

		zCVob* camVob = ogame->GetCamera()->connectedVob;
		zCCamera* cam = ogame->GetCamera();
		zVEC3 currentPos = camVob->GetPositionWorld();
		zCArray<zCVob*> baseVobList;
		zCArray<zCVob*> resVobList;
		zCArray<zCVob*> resultVobList;
		int bBoxSize = 2000;
		int radius_sp = 220;
		zCVob* tryVob = NULL;
		int dist = 10e9;
		int stepDist = 25;
		bool flagExit = false;
		

		box.maxs = camVob->GetPositionWorld() + zVEC3(bBoxSize, bBoxSize, bBoxSize);
		box.mins = camVob->GetPositionWorld() - zVEC3(bBoxSize, bBoxSize, bBoxSize);
		ogame->GetWorld()->CollectVobsInBBox3D(baseVobList, box);



		zVEC3 ray00, ray, p;
		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = 1;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		ray = ray.Normalize();
		
		for (int i = 0; i < baseVobList.GetNumInList(); i++) {


			zCVob* vob = baseVobList[i];

			if (vob
				&& vob != camVob
				&& !dynamic_cast<zCVobWaypoint*>(vob)
				&& !dynamic_cast<zCVobSpot*>(vob)
				&& !dynamic_cast<zCVobLight*>(vob)
				&& !dynamic_cast<zCVobLevelCompo*>(vob)
				&& !dynamic_cast<zCZone*>(vob)
				&& vob->GetVisual()
				&& vob->GetVisual()->GetVisualName().Search(".PFX", 1) == -1
				&& vob->GetVisual()->GetVisualName().Search(".pfx", 1) == -1
				&& vob != currentVobRender
				&& vob != pfxManager.testVob
				&& vob != currenItemRender	
				&& vob != bboxMaxsVob
				&& vob != bboxMinsVob
				&& vob != floorVob
				&& !IsSpacerVob(vob)
				)
			{
				zVEC3 sphInt = IsSphIntersect(camVob->GetPositionWorld(), vob->GetPositionWorld(), ray, radius_sp);

				if (sphInt != NULL)
				{
					resVobList.Insert(vob);
				}

			}
		}

		//cmd << "Intersect count: " << resVobList.GetNumInList() << endl;

		int i_num = 0;

		for (int i = 0; i < resVobList.GetNumInList(); i++)
		{
			int cur_dist = Dist(camVob, resVobList[i]);

			if (cur_dist < dist)
			{
				dist = cur_dist;
				i_num = i;
			}


		}

		if (resVobList.GetNumInList() > 0)
		{
			pFoundVob = resVobList[i_num];
		}

		return pFoundVob;
	}

	void SpacerApp::PickVobNew(bool ctrlUsed)
	{
		auto cam = ogame->GetCamera();
		float rayLength = -1;
		auto world = ogame->GetWorld();

		const zVALUE RAY_DIST = 60000.0f;

		cam->Activate();

		zPOINT3 ray00, ray, p;

		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = RAY_DIST;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		if (rayLength>0)
		{
			ray.Normalize();
			ray *= rayLength;
		};

		world->traceRayReport.Clear();
		world->traceRayIgnoreVobFlag = TRUE;
		int	traceFlags = zTRACERAY_STAT_POLY |
			zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		if (ctrlUsed)
		{
			traceFlags |= zTRACERAY_VOB_BBOX;
			//traceFlags |= zTRACERAY_VOB_OBB;
		}
		
		//traceFlags |= zTRACERAY_VOB_OBB;
		//const 
		//world->traceRayIgnoreVobFlag = FALSE;

		zCArray<zCVob*> ignoreList;

		//cmd << "KeyCtrl: " << ctrlUsed << endl;
		
		zCVob* pFoundVob = NULL;

		while (true)
		{
			zBOOL hit = world->TraceRayNearestHit(ray00, ray, &ignoreList, traceFlags);


			pFoundVob = world->traceRayReport.foundVob;

			if (!pFoundVob)
			{
				break;
			}


			if (pFoundVob)
			{

				zCVisual* visual = pFoundVob->GetVisual();

				if (visual)
				{
					//cmd << "Try Visual: " + visual->GetVisualName() << endl;
				}

				auto wp = pFoundVob->CastTo<zCVobWaypoint>();
				auto fp = pFoundVob->CastTo<zCVobSpot>();

				// ignore there vobs
				if (pFoundVob == pfxManager.testVob 
					|| pFoundVob == currentVobRender 
					|| pFoundVob == currenItemRender
					|| pFoundVob == bboxMaxsVob || pFoundVob == bboxMinsVob || pFoundVob == floorVob || pFoundVob == ogame->GetCameraVob() || IsSpacerVob(pFoundVob))
				{
					/*
					cmd << "protect vob" << endl;

					cmd << "pFoundVob" << Z (int)pFoundVob  << endl;
					cmd << "pfxManager.testVob" << Z(int)pfxManager.testVob << endl;
					cmd << "currentVobRender" << Z(int)currentVobRender << endl;
					cmd << "currenItemRender" << Z(int)currenItemRender << endl;
					cmd << "bboxMaxsVob" << Z(int)bboxMaxsVob << endl;
					cmd << "bboxMinsVob" << Z(int)bboxMinsVob << endl;
					cmd << "floorVob" << Z(int)floorVob << endl;
					cmd << "ogame->GetCameraVob()" << Z(int)ogame->GetCameraVob() << endl;

					*/
					ignoreList.InsertEnd(pFoundVob);
					continue;
				}

				if (visual && ctrlUsed && (visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1))
				{
					ignoreList.InsertEnd(pFoundVob);
					//cmd << "ignore pfx" << endl;
					continue;
						
				}
				
				
				if (ctrlUsed)
				{
					float angle = GetAngleBetweenVectors(ogame->GetCameraVob()->GetAtVectorWorld(), (pFoundVob->GetPositionWorld() - ogame->GetCameraVob()->GetPositionWorld()).Normalize());
					float fovH = ogame->GetCamera()->fovH * 180 / PI;

					//print.PrintRed(Z angle + "/" + Z fovH + "/" + Z (fovH / 2 + 10));

					if (angle >= fovH / 2 + 10)
					{
						ignoreList.InsertEnd(pFoundVob);
						continue;
					}
				}

				//cmd << "Vob found: " << endl;
				break;
				
			}

		}


		if (!pFoundVob && ctrlUsed)
		{
			//cmd << "try new selection" << endl;
			ogame->GetWorld()->traceRayReport.foundVob = TrySpherePick();
		}
		/*
		cmd << "traceRayVobList: " <<  world->traceRayVobList.GetNum() << endl;


		for (int i = 0; i < world->traceRayVobList.GetNum(); i++)
		{
			zCVisual* visual = world->traceRayVobList.GetSafe(i)->GetVisual();

			if (visual)
			{
				cmd << "List Visual: " << visual->GetVisualName() << endl;
			}
		}
		*/

		
		world->traceRayIgnoreVobFlag = false;

		
		//cmd << "========" << endl;
	}
	void SpacerApp::PickVob()
	{

		//cmd << "Error 0" << endl;

		// the overlap pick menu is open: the game reads the mouse button
		// globally, so a click on the menu must not start a map pick
		if (pickMenuActive)
			return;

		if (!theApp.TryPickMouse() || !zCVob::s_renderVobs || camMan.cameraRun || GetSelectedTool() == TM_BBOXEDIT)
		{
			//print.PrintRed("Error: 1");
			return;
		}

		bool ctrlKeyPressed = zinput->KeyPressed(KEY_LCONTROL);

		if (filterPickVobIndex != 0)
		{
			PickVobFilter();
		}
		else
		{

			//cmd << "Error 1: " << ctrlKeyPressed << endl;
			PickVobNew(ctrlKeyPressed);
		}

		// optional overlap menu: several vobs share the pick ray, let the
		// user choose instead of auto-selecting the nearest hit; the active
		// Vob Selection filter is applied to the menu candidates
		bool pickMenuDebug = false; // TEMP: trace showPickMenu until verified in game

		if (!ctrlKeyPressed)
		{
			int pickMenu = theApp.options.GetIntVal("showPickMenu");

			if (pickMenuDebug)
				cmd << "[PICK] click: showPickMenu=" << pickMenu << " filter=" << filterPickVobIndex << endl;

			if (pickMenu)
			{
				zCVob* normalHit = ogame->GetWorld()->traceRayReport.foundVob;

				if (TryShowPickMenu(normalHit))
					return;
			}
		}

		//ogame->GetWorld()->PickScene(*ogame->GetCamera(), pickTryEntry.ax, pickTryEntry.ay, -1);		


		zCVob* foundVob = ogame->GetWorld()->traceRayReport.foundVob;

		ogame->GetWorld()->traceRayReport.Clear();

		if ((theApp.pickedVob == foundVob && theApp.pickedVob != NULL))
		{
			//print.PrintRed("Error: 2");
			return;
		}



		oCVisualFX* pVisualVob = dynamic_cast<oCVisualFX*>(foundVob);
		

		if (pVisualVob)
		{
			
			oCItem* pItem = dynamic_cast<oCItem*>(pVisualVob->origin);

			if (pItem)
			{
				foundVob = pVisualVob->origin;
			}

		}



		/*
		if (foundVob && zinput->KeyPressed(KEY_LCONTROL))
		{
			zCVisual* visual = foundVob->GetVisual();

			if (visual && (visual->GetVisualName().Search(".PFX", 1) == -1 || visual->GetVisualName().Search(".pfx", 1) == -1))
			{
				foundVob = NULL;
			}
		}
		*/

		if (!foundVob && isGrattControlActive)
		{
			SetSelectedVob(NULL);
		}

		


		if (zinput->KeyPressed(KEY_LSHIFT))
		{
			//print.PrintRed("Selected second waypoint");
			pickedWaypoint2nd = dynamic_cast<zCVobWaypoint*>(foundVob);
		}
		else
		{

			ApplyPickSelection(foundVob);

		}


		if (!theApp.pickedVob)
		{
			//(callVoidFunc)GetProcAddress(theApp.module, "ClearSelectedObjectInObjTree")();
		}



	}




	// Selection part of a completed pick; also used by the overlap menu
	// (Extern_SelectVobFromMenu) when the user chooses a candidate vob
	void SpacerApp::ApplyPickSelection(zCVob* foundVob)
	{
		if ((pickedVob != foundVob && pickedVob != NULL))
		{
			pickedVob->drawBBox3D = false;
		}

		SetSelectedVob(foundVob, "PickSingle");

		if (pickedVob)
		{
			std::cout << "Union: OnSelectVob " << GetVobName(pickedVob) << " Parent: " << pickedVob->GetParent() << std::endl;

			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)pickedVob);
		}
		SelectObject(pickedVob, false);
	}

	// '|' is the row column separator, so it must not appear inside names
	static void SanitizePickRow(const zSTRING& src, char* dst, int dstSize)
	{
		int i = 0;
		const char* s = src.ToChar();

		if (s)
			for (; s[i] && i < dstSize - 1; i++)
				dst[i] = (s[i] == '|') ? '/' : s[i];

		dst[i] = 0;
	}

	// Vob Selection filter (VobList window) predicate — the same semantics
	// as the PickVobFilter chain; the pick menu reuses it for candidates
	static bool MatchesPickFilter(zCVob* vob, int filterIndex)
	{
		if (filterIndex == 1)
			return (bool)vob->CastTo<oCItem>();

		if (filterIndex == 2)
			return (bool)vob->CastTo<zCVobSpot>() || (bool)vob->CastTo<zCVobWaypoint>();

		if (filterIndex == 3)
			return (bool)vob->CastTo<zCVobWaypoint>();

		if (filterIndex == 4)
			return (bool)vob->CastTo<zCVobSpot>();

		if (filterIndex == 5)
			return (bool)vob->CastTo<oCMOB>();

		if (filterIndex == 6)
			return (bool)vob->GetCollDetDyn();

		if (filterIndex == 7)
			return (bool)vob->CastTo<oCMobInter>();

		if (filterIndex == 8)
			return (bool)vob->CastTo<zCVobLight>();

		if (filterIndex == 9)
			return (bool)vob->CastTo<zCVobSound>();

		if (filterIndex == 10)
		{
			zCVisual* visual = vob->GetVisual();
			return !(visual && (visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1));
		}

		// invisible only: same definition as PickVobInvisible
		if (filterIndex == 11)
			return vob->GetVisual() && !vob->GetShowVisual();

		if (filterIndex == 12)
		{
			zCVisual* visual = vob->GetVisual();
			return !(visual && visual->CastTo<zCDecal>());
		}

		if (filterIndex == 13)
		{
			zCVisual* visual = vob->GetVisual();
			return !(visual && (visual->CastTo<zCDecal>() || visual->GetVisualName().Search(".PFX", 1) != -1 || visual->GetVisualName().Search(".pfx", 1) != -1));
		}

		return true; // 0 (none) and any other index
	}

	// Overlap pick menu. Two sources share the click:
	//  1) vobs with real hittable geometry - the mesh chain (nearest-hit
	//     traces with an ever growing ignoreList); they never enter the menu
	//     via bbox, the ray must actually hit them. A mesh hit ends the pick
	//     directly: the nearest hit is selected, no menu;
	//  2) vobs without hittable geometry (hidden visuals, animated vobs,
	//     pfx, ...) - the last trace's loose traceRayVobList collection,
	//     filtered by a real bbox-ray intersection test. The menu only
	//     appears for such non-geometry overlaps.
	// Exceptions in case 2: vobs behind the camera are dropped,
	// zCVobLevelCompo is dropped, lights are collected by radius (50 sphere
	// around the center - no visual, huge radius bbox), pfx needs its center
	// within 50 of the ray, vobs without a visual are editor junk (the zones
	// land here) and skipped.
	// When several candidates share the click, hand the list to the UI instead
	// of auto-selecting the nearest hit. Returns false when the normal
	// selection should proceed; normalHit is restored into the trace report in
	// that case (the chain traces overwrite it).
	bool SpacerApp::TryShowPickMenu(zCVob* normalHit)
	{
		bool debug = false; // TEMP: trace until the menu is verified in game

		zCWorld* wld = ogame->GetWorld();

		if (!wld)
			return false;

		zCVob* camVob = ogame->GetCameraVob();
		zVEC3 camPos = camVob->GetPositionWorld();

		// the same ray as PickVobNew builds for the pick
		auto cam = ogame->GetCamera();

		cam->Activate();

		zPOINT3 ray00, ray, p;

		cam->camMatrixInv.GetTranslation(ray00);
		p.n[VZ] = 60000.0f;
		cam->BackProject(pickTryEntry.ax, pickTryEntry.ay, p);
		p = cam->camMatrixInv * p;
		ray = p - ray00;

		int traceFlags = zTRACERAY_STAT_POLY |
			zTRACERAY_POLY_TEST_WATER;

		if (zCVob::s_showHelperVisuals)
			traceFlags |= zTRACERAY_VOB_TEST_HELPER_VISUALS;

		zCArray<zCVob*> ignoreList;
		std::vector<zCVob*> candidates;
		zVEC3 rayV(ray.n[0], ray.n[1], ray.n[2]);

		// fx visuals: particles and sprite effects (.PFX/.TGA - fire,
		// flares, ...) have no collision mesh, the chain can never hit
		// them; they are collected by radius like pfx everywhere below
		auto isFxVisual = [](zCVob* vob) -> bool
		{
			zCVisual* vis = vob->GetVisual();

			return vis
				&& (vis->GetVisualName().Search(".PFX", 1) != -1
					|| vis->GetVisualName().Search(".pfx", 1) != -1
					|| vis->GetVisualName().Search(".TGA", 1) != -1
					|| vis->GetVisualName().Search(".tga", 1) != -1);
		};

		// case 1: mesh chain - vobs with real hittable geometry, near to far
		while (true)
		{
			wld->TraceRayNearestHit(ray00, ray, &ignoreList, traceFlags);

			zCVob* vob = wld->traceRayReport.foundVob;

			if (!vob)
				break;

			if (debug)
				cmd << "[PICK] chain hit: " << GetVobNameSafe(vob) << endl;

			// same ignores as the nearest-hit loop of PickVobNew, plus the
			// non-scene classes (lights/sounds are helpers collected by
			// radius; waypoints/spots are pickable point vobs now)
			bool candidate = !(vob == ogame->GetCamera()->connectedVob
				|| vob == camVob
				|| vob == pfxManager.testVob
				|| vob == currentVobRender
				|| vob == currenItemRender
				|| vob == bboxMaxsVob
				|| vob == bboxMinsVob
				|| vob == floorVob
				|| vob == GetSelectedVob()
				|| IsSpacerVob(vob)
				|| vob->CastTo<zCVobSound>()
				|| vob->CastTo<zCVobLight>()
				|| vob->CastTo<zCVobLevelCompo>()
				|| !MatchesPickFilter(vob, filterPickVobIndex));

			// this vob is covered by the ray now: ignore it and trace further
			ignoreList.InsertEnd(vob);

			if (candidate)
			{
				bool dup = false;

				for (size_t k = 0; k < candidates.size(); k++)
					if (candidates[k] == vob)
					{
						dup = true;
						break;
					}

				if (!dup)
					candidates.push_back(vob);
			}
		}

		// static geometry (wall/floor) blocks the view: the ray's hit point
		// with it is the distance limit - nothing behind becomes a candidate
		// (the mesh chain above cannot pass the wall either: the engine
		// compares vob hits with the static hit distance)
		zVALUE wallDist = -1;

		if (wld->traceRayReport.foundHit && wld->traceRayReport.foundPoly)
			wallDist = (wld->traceRayReport.foundIntersection - ray00).Length();

		if (debug)
			cmd << "[PICK] wallDist=" << wallDist << " chainCandidates=" << candidates.size() << endl;

		// mesh hit rule: if the ray hit real geometry the aim is
		// unambiguous - take the nearest mesh hit, select it directly, no
		// menu - unless hidden (showVisual=0) real-mesh vobs share the ray:
		// they join the candidates and the menu lets the user choose.
		// Exception: WP/FP point vobs in the candidates - the user picks
		// among the overlapping points via the menu, no direct pick
		bool meshHit = !candidates.empty();
		bool hasWpFp = false;

		for (size_t i = 0; i < candidates.size(); i++)
			if (candidates[i]->CastTo<zCVobWaypoint>()
				|| candidates[i]->CastTo<zCVobSpot>())
			{
				hasWpFp = true;
				break;
			}

		if (debug)
			cmd << "[PICK] meshHit=" << meshHit << " hasWpFp=" << hasWpFp << endl;

		if (meshHit && !hasWpFp)
		{
			std::vector<zCVob*> hiddenMesh;

			for (int i = 0; i < wld->traceRayVobList.GetNum(); i++)
			{
				zCVob* vob = wld->traceRayVobList.GetSafe(i);

				if (!vob)
					continue;

				if (vob == ogame->GetCamera()->connectedVob
					|| vob == camVob
					|| vob == pfxManager.testVob
					|| vob == currentVobRender
					|| vob == currenItemRender
					|| vob == bboxMaxsVob
					|| vob == bboxMinsVob
					|| vob == floorVob
					|| vob == GetSelectedVob()
					|| IsSpacerVob(vob)
					|| vob->CastTo<zCVobLevelCompo>()
					|| !MatchesPickFilter(vob, filterPickVobIndex))
					continue;

				if ((vob->GetPositionWorld() - camPos).Dot(rayV) < 0.0f)
					continue;

				if (wallDist >= 0 && (vob->GetPositionWorld() - ray00).Length() > wallDist)
					continue;

				// only the hidden real mesh: visual present, showVisual=0
				zCVisual* vis = vob->GetVisual();

				if (!vis || vob->GetShowVisual())
					continue;

				float scaleMin, scaleMax;

				if (vob->bbox3D.IsIntersecting(ray00, ray, scaleMin, scaleMax)
					&& scaleMax >= 0.0f && scaleMin <= 1.0f)
				{
					bool dup = false;

					for (size_t k = 0; k < candidates.size(); k++)
						if (candidates[k] == vob)
						{
							dup = true;
							break;
						}

					for (size_t k = 0; k < hiddenMesh.size(); k++)
						if (hiddenMesh[k] == vob)
						{
							dup = true;
							break;
						}

					if (!dup)
						hiddenMesh.push_back(vob);
				}
			}

			if (hiddenMesh.empty())
			{
				if (debug)
					cmd << "[PICK] mesh direct pick, hiddenMesh empty" << endl;

				wld->traceRayReport.foundVob = candidates[0];
				return false;
			}

			if (debug)
				cmd << "[PICK] mesh + hiddenMesh=" << hiddenMesh.size() << " -> menu" << endl;

			// nearest mesh hit + the hidden mesh vobs: the menu shows
			zCVob* nearest = candidates[0];
			candidates.clear();
			candidates.push_back(nearest);

			for (size_t k = 0; k < hiddenMesh.size(); k++)
				candidates.push_back(hiddenMesh[k]);
		}

		// case 2: the last trace's traceRayVobList (loose ray-bbox collection)
		// holds the vobs the mesh chain cannot hit - hidden visuals, animated
		// vobs, pfx and the like. Real-geometry vobs are skipped here: they
		// only qualify via the chain above (the ray must hit them).
		const float LIGHT_RAY_SIZE = 50.0f;
		const float PFX_RAY_SIZE = 50.0f;
		const float WP_FP_RAY_SIZE = 30.0f;

		for (int i = 0; i < wld->traceRayVobList.GetNum(); i++)
		{
			zCVob* vob = wld->traceRayVobList.GetSafe(i);

			if (!vob)
				continue;

			if (debug)
			{
				zCVisual* vdbg = vob->GetVisual();

				cmd << "[PICK] list " << i << ": " << GetVobNameSafe(vob)
					<< " vis=" << (vdbg ? vdbg->GetVisualName().ToChar() : "-")
					<< " show=" << (vob->GetShowVisual() ? 1 : 0)
					<< " dCam=" << (vob->GetPositionWorld() - camPos).Length()
					<< endl;
			}

			// standard ignores: editor helpers, camera, current selection
			if (vob == ogame->GetCamera()->connectedVob
				|| vob == camVob
				|| vob == pfxManager.testVob
				|| vob == currentVobRender
				|| vob == currenItemRender
				|| vob == bboxMaxsVob
				|| vob == bboxMinsVob
				|| vob == floorVob
				|| vob == GetSelectedVob()
				|| IsSpacerVob(vob)
				|| vob->CastTo<zCVobLevelCompo>()
				|| !MatchesPickFilter(vob, filterPickVobIndex))
				continue;

			// behind the camera: the loose collection and the line-sphere
			// tests can still catch it (huge light radius bbox, pfx volume,
			// infinite ray line) - the vob center must be in the ray half-space
			if ((vob->GetPositionWorld() - camPos).Dot(rayV) < 0.0f)
				continue;

			// behind the static wall hit
			if (wallDist >= 0 && (vob->GetPositionWorld() - ray00).Length() > wallDist)
				continue;

			// dup check for every branch below: the engine collection can
			// hold the same vob more than once (bbox spans BSP leaves)
			bool dup = false;

			for (size_t k = 0; k < candidates.size(); k++)
				if (candidates[k] == vob)
				{
					dup = true;
					break;
				}

			if (dup)
				continue;

			// light: collected by radius (small sphere around the center) -
			// lights have no visual and their bbox is the huge light radius
			if (vob->CastTo<zCVobLight>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, LIGHT_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// waypoint / freepoint (WP/FP): point vobs that can nearly
			// coincide - collect every one within 30 of the ray so the menu
			// lets the user pick among the overlapping points (they have no
			// visual, so the no-visual skip below would drop them)
			if (vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobSpot>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, WP_FP_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// no visual: editor junk (waypoints, sounds, ...) - skip; a
			// visual present (even hidden, showVisual=false) stays in play
			zCVisual* visual = vob->GetVisual();

			if (!visual)
				continue;

			// pfx / fx sprites: center within 50 of the ray
			if (isFxVisual(vob))
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, PFX_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// real hittable geometry: case 1 territory (the chain above) -
			// never via bbox; animated vobs are case 2 (the tracer skips
			// their mesh)
			if (vob->GetShowVisual() && !vob->CastTo<zCVobAnimate>())
				continue;

			// everything else: real bbox-ray intersection test (the engine
			// collection is loose - vobs beside the ray can be in the list);
			// the interval must fall inside the ray segment (t in [0..1])
			float scaleMin, scaleMax;

			if (vob->bbox3D.IsIntersecting(ray00, ray, scaleMin, scaleMax)
				&& scaleMax >= 0.0f && scaleMin <= 1.0f)
			{
				candidates.push_back(vob);
			}
		}

		// animate vobs, lights, sounds and WP/FP point vobs: the tracer's
		// leaf collection can miss them (animate vobs move, lights live in a
		// separate leaf list, sounds are zone subclasses dropped by the zone
		// check, WP/FP can sit beside an axis-aligned ray's thin bbox) -
		// collect them from the global class lists and run the same rules
		zCArray<zCVob*> classList;
		wld->SearchVobListByBaseClass(zCVobAnimate::classDef, classList, 0);
		wld->SearchVobListByClass(zCVobLight::classDef, classList, 0);
		wld->SearchVobListByBaseClass(zCVobSound::classDef, classList, 0);
		wld->SearchVobListByBaseClass(zCVobWaypoint::classDef, classList, 0);
		wld->SearchVobListByBaseClass(zCVobSpot::classDef, classList, 0);

		if (debug)
			cmd << "[PICK] classdef collect: " << classList.GetNumInList() << endl;

		for (int i = 0; i < classList.GetNumInList(); i++)
		{
			zCVob* vob = classList.GetSafe(i);

			if (!vob)
				continue;

			// same ignores as the trace list loop
			if (vob == ogame->GetCamera()->connectedVob
				|| vob == camVob
				|| vob == pfxManager.testVob
				|| vob == currentVobRender
				|| vob == currenItemRender
				|| vob == bboxMaxsVob
				|| vob == bboxMinsVob
				|| vob == floorVob
				|| vob == GetSelectedVob()
				|| IsSpacerVob(vob)
				|| !MatchesPickFilter(vob, filterPickVobIndex))
				continue;

			// behind the camera
			if ((vob->GetPositionWorld() - camPos).Dot(rayV) < 0.0f)
				continue;

			// behind the static wall hit
			if (wallDist >= 0 && (vob->GetPositionWorld() - ray00).Length() > wallDist)
				continue;

			bool dup = false;

			for (size_t k = 0; k < candidates.size(); k++)
				if (candidates[k] == vob)
				{
					dup = true;
					break;
				}

			if (dup)
				continue;

			// light: collected by radius (small sphere around the center)
			if (vob->CastTo<zCVobLight>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, LIGHT_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// sound: zone subclass, no visual, huge radius bbox (default
			// 1500) - same rule as light (small sphere around the center)
			if (vob->CastTo<zCVobSound>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, LIGHT_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// waypoint / freepoint (WP/FP): point vobs that can nearly
			// coincide - collect every one within 30 of the ray (the global
			// class list catches them even when the ray's thin bbox misses)
			if (vob->CastTo<zCVobWaypoint>() || vob->CastTo<zCVobSpot>())
			{
				if (IsSphIntersect(camPos, vob->GetPositionWorld(), rayV, WP_FP_RAY_SIZE) != NULL)
					candidates.push_back(vob);

				continue;
			}

			// animate: the engine's own test, exactly like the ctrl pick
			// mode (zTRACERAY_VOB_BBOX stops zCVob::TraceRay at the bbox
			// stage, the mesh test never runs)
			zTTraceRayReport report;

			if (vob->TraceRay(ray00, ray, zTRACERAY_VOB_BBOX, report))
				candidates.push_back(vob);
		}

		// pfx near geometry rule: if a real-geometry body shares the click,
		// a pfx candidate farther than 50 from the nearest geometry vob is
		// rejected (a distant pfx clipping the ray is not part of the body)
		{
			std::vector<zCVob*> geoVobs;

			for (size_t i = 0; i < candidates.size(); i++)
			{
				zCVob* vob = candidates[i];
				zCVisual* vis = vob->GetVisual();

				if (vis
					&& vob->GetShowVisual()
					&& !vob->CastTo<zCVobAnimate>()
					&& !isFxVisual(vob))
					geoVobs.push_back(vob);
			}

			if (!geoVobs.empty())
			{
				for (size_t i = candidates.size(); i > 0; i--)
				{
					zCVob* vob = candidates[i - 1];
					bool isPfx = isFxVisual(vob);

					if (!isPfx)
						continue;

					// distance to the nearest geometry vob
					float minDist = 1000000.0f;
					zVEC3 pos = vob->GetPositionWorld();

					for (size_t k = 0; k < geoVobs.size(); k++)
					{
						float d = pos.Distance(geoVobs[k]->GetPositionWorld());

						if (d < minDist)
							minDist = d;
					}

					if (minDist > 50.0f)
						candidates.erase(candidates.begin() + (i - 1));
				}
			}
		}

		// sort by vob type: real geometry bodies first, then pfx, then
		// lights, everything else (animate, hidden visuals, ...) last;
		// inside a group by distance from the camera (ascending)
		auto pickRank = [&](zCVob* vob) -> int
		{
			if (vob->CastTo<zCVobLight>())
				return 2;

			if (isFxVisual(vob))
				return 1;

			zCVisual* vis = vob->GetVisual();

			if (vis && vob->GetShowVisual() && !vob->CastTo<zCVobAnimate>())
				return 0;

			return 3;
		};

		for (size_t i = 1; i < candidates.size(); i++)
		{
			zCVob* cur = candidates[i];
			int curRank = pickRank(cur);
			float curDist = cur->GetPositionWorld().Distance(camPos);
			size_t j = i;

			while (j > 0)
			{
				zCVob* prev = candidates[j - 1];
				int prevRank = pickRank(prev);

				if (prevRank > curRank
					|| (prevRank == curRank
						&& prev->GetPositionWorld().Distance(camPos) > curDist))
				{
					candidates[j] = prev;
					j--;
				}
				else
					break;
			}

			candidates[j] = cur;
		}

		if (debug)
		{
			cmd << "[PICK] candidates=" << candidates.size();

			for (size_t i = 0; i < candidates.size(); i++)
				cmd << " | " << GetVobName(candidates[i]).ToChar();

			cmd << endl;
		}

		if (candidates.size() < 2)
		{
			// the chain traces overwrote the report: put the normal pick
			// result back so PickVob selects as before. Exception: the mesh
			// hit nothing but a single bbox-only vob (animate, hidden
			// visual, ...) stands on the ray - select it like the ctrl
			// pick mode does
			if (!normalHit && candidates.size() == 1)
				wld->traceRayReport.foundVob = candidates[0];
			else
				wld->traceRayReport.foundVob = normalHit;

			return false;
		}

		// stack protocol (LIFO): rows pushed last-to-first, count pushed on top;
		// one row = "addr|name|visual|distance in meters"
		for (size_t i = candidates.size(); i > 0; i--)
		{
			zCVob* vob = candidates[i - 1];
			float distM = vob->GetPositionWorld().Distance(camPos) / 100.0f;

			char nameBuf[128];
			char visualBuf[128];
			char rowBuf[320];

			zSTRING name = GetVobName(vob);
			zSTRING visual = vob->GetVisual() ? vob->GetVisual()->GetVisualName() : zSTRING("");

			SanitizePickRow(name, nameBuf, sizeof(nameBuf));
			SanitizePickRow(visual, visualBuf, sizeof(visualBuf));

			sprintf_s(rowBuf, sizeof(rowBuf), "%u|%s|%s|%.1f", (uint)vob, nameBuf, visualBuf, distM);

			Stack_PushString(rowBuf);
		}

		Stack_PushInt((int)candidates.size());

		static auto showMenu = (callVoidFunc)GetProcAddress(theApp.module, "ShowPickMenu");

		if (!showMenu)
		{
			if (debug)
				cmd << "[PICK] ShowPickMenu export not found, fallback to normal pick" << endl;

			// no UI export: drop what was pushed, restore the normal pick
			Stack_Pop();
			for (size_t i = 0; i < candidates.size(); i++)
				Stack_Pop();

			wld->traceRayReport.foundVob = normalHit;
			return false;
		}

		if (debug)
			cmd << "[PICK] menu: candidates=" << candidates.size() << endl;

		pickMenuActive = true;
		showMenu();
		return true;
	}


	void SpacerApp::SetProperties(zSTRING& propString, zSTRING classNameVob)
	{
		char* str = propString.ToChar();
		char* className = classNameVob.ToChar();



		OutFile("SetProperties: " + A classNameVob, false);

		static auto AddProps = (callVoidFunc)GetProcAddress(theApp.module, "AddProps");

		Stack_PushString(className);
		Stack_PushString(str);

		AddProps();


	}

	void SpacerApp::SelectObject(zCObject* object, bool clearInput, bool isMatrixUpdate)
	{
		OutFile("SelectObject: object " + AHEX32((uint)object), true);

		if (!isMatrixUpdate)
		{
			theApp.CollectTargetListTrigger();
		}


		if (object)
		{
			if (current_object)
			{
				zRELEASE(current_object);
			}


			current_object = object;
			if (current_object) current_object->AddRef();


			OutFile("SelectObject: current_object " + AHEX32((uint)current_object), true);

			zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, FALSE, 0);

			arch->SetStringEOL(zSTRING("\n"));
			arch->WriteObject(object);
			zSTRING arcString;
			arch->GetBufferString(arcString);

			zCVob* vob = (zCVob*)(object);
			zSTRING className = vob->_GetClassDef()->className;


			//cmd << "Get Props: " << arcString << endl;

			if (isMatrixUpdate)
			{
				char* str = arcString.ToChar();

				Stack_PushString(str);

				static auto updateMatrixVob = (callVoidFunc)GetProcAddress(theApp.module, "UpdateMatrixVob");
				updateMatrixVob();
			}
			else
			{
				SetProperties(arcString, className);
			}
			



			arch->Close();
			zRELEASE(arch);

			/*
			vob->BeginMovement();
			vob->SetPositionWorld(vob->GetPositionWorld());
			vob->EndMovement(1);
			*/
			
		}
		else
		{
			static auto AddProps = (callVoidFunc)GetProcAddress(theApp.module, "AddProps");

			Stack_PushString("");
			Stack_PushString("");

			AddProps();

			//(callVoidFunc)GetProcAddress(theApp.module, "ClearSelectedObjectInObjTree")();
		}

		zinput->ClearLeftMouse();

		if (clearInput && !isMatrixUpdate)
		{
			//cmd << "clear" << endl;
			zinput->ClearKeyBuffer();
		}
		
	}


	void SpacerApp::ApplyProps(CString str, CString nameCurrent, CString visualStr, int posChanged)
	{
		zSTRING propString = zSTRING(str);
		zSTRING name = zSTRING(nameCurrent);
		zSTRING visual = zSTRING(visualStr);

		
		//cmd << "Player: " << AHEX32((uint)player) << endl;

		if (player)
		{
			//cmd << "Player: world " << AHEX32((uint)player->homeWorld) << endl;
		}
		//Message::Box("Apply 1");
		//OutFile("ApplyProps: " + A name, true);
		
		auto pickMode = theApp.GetPickMode();

		if (pickMode == SWM_MATERIALS && mm.IsMaterialSelected())
		{
			
			auto selPoly = mm.GetCurrentSelection();

			zCMaterial* currentMat = selPoly->GetMaterial();

			if (selPoly && currentMat)
			{
				cmd << "ApplyProps for material " << AHEX32((uint)currentMat) << endl;

				zCBuffer buf(propString.ToChar(), propString.Length());
				zCArchiver* arch = zarcFactory->CreateArchiverRead(&buf, 0);
				arch->SetStringEOL(zSTRING("\n"));



				arch->ReadObject(currentMat);
				arch->Close();
				zRELEASE(arch);

				Stack_PushString(currentMat->GetName());
				theApp.exports.MatFilter_AddCurrentFilterIndexToSave();
			}
		}
		else if (mm.matSelectedInTree)
		{
			zCMaterial* currentMat = mm.matSelectedInTree;

			cmd << "ApplyProps for material " << AHEX32((uint)currentMat) << endl;

			zCBuffer buf(propString.ToChar(), propString.Length());
			zCArchiver* arch = zarcFactory->CreateArchiverRead(&buf, 0);
			arch->SetStringEOL(zSTRING("\n"));



			arch->ReadObject(currentMat);
			arch->Close();
			zRELEASE(arch);

			Stack_PushString(currentMat->GetName());
			theApp.exports.MatFilter_AddCurrentFilterIndexToSave();
		}
		else if (current_object)
		{
			cmd << "ApplyProps for vob " << AHEX32((uint)current_object) << endl;
			zCVob* oldVob = dynamic_cast<zCVob*>(current_object);

			zSTRING lastName = current_object->GetObjectName();
			zSTRING lastVisual = oldVob && oldVob->GetVisual() ? oldVob->GetVisual()->GetVisualName() : "";

			zCWaypoint* wpObj = NULL;

			if (ogame->GetWorld()->wayNet) 
			{
				wpObj = ogame->GetWorld()->wayNet->GetWaypoint(lastName);
			}


			zVEC3 lastPos = oldVob->GetPositionWorld();
			auto rotRight = oldVob->trafoObjToWorld.GetRightVector();
			auto rotUp = oldVob->trafoObjToWorld.GetUpVector();
			auto rotAt = oldVob->trafoObjToWorld.GetAtVector();
			auto rotMat = oldVob->trafoObjToWorld.ExtractRotation();

			zCBuffer buf(propString.ToChar(), propString.Length());
			zCArchiver* arch = zarcFactory->CreateArchiverRead(&buf, 0);
			arch->SetStringEOL(zSTRING("\n"));



			arch->ReadObject(current_object);
			arch->Close();
			zRELEASE(arch);

			//cmd << "ApplyProps for vob 2 " << AHEX32((uint)current_object) << endl;

			//Message::Box("Apply 2");
			zCVob* vob = dynamic_cast<zCVob*>(current_object);

			if (vob)
			{
				//cmd << "Apply " << vob->GetVobName() << " posChanged: " << posChanged << endl;


				if (posChanged == 0 && lastPos != vob->GetPositionWorld())
				{
					//cmd << "lastPos: " << lastPos.ToString() << endl;
					//cmd << "archivePos: " << vob->GetPositionWorld().ToString() << endl;

					//vob->BeginMovement();
					HandleVobTranslation(vob, lastPos);
					//vob->EndMovement(1);

					//cmd << "newPos: " << vob->GetPositionWorld().ToString() << endl;

					//cmd << "Set pos: " << lastPos.ToString() << endl;

					//(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
					//SelectObject(current_object);

					(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
					SelectObject(current_object);
				}

				// fix not updating dx11 render position
				if (posChanged && IsDx11Active())
				{
					HandleVobTranslation(vob, vob->GetPositionWorld());
				}
				
				/*
				vob->trafoObjToWorld.SetRightVector(rotMat.GetRightVector3());
				vob->trafoObjToWorld.SetUpVector(rotMat.GetUpVector3());
				vob->trafoObjToWorld.SetAtVector(rotMat.GetAtVector3());
				*/
				
				//vob->trafoObjToWorld.ResetRotation();

				/*
				vob->ResetRotationsLocal();
				vob->ResetRotationsWorld();

				vob->trafoObjToWorld.SetRightVector(rotRight);
				vob->trafoObjToWorld.SetUpVector(rotUp);
				vob->trafoObjToWorld.SetAtVector(rotAt);
				*/
				
		

				if (vob->GetVisual())
				{

					if (GetFileExtension(visual) != GetFileExtension(lastVisual))
					{
						//print.PrintRed(GetFileExtension(visual) + "/" + GetFileExtension(vob->GetVisual()->GetVisualName()));
						//print.PrintRed("Clean wind: " + A visual + "/" + A vob->GetVisual()->GetVisualName());
						(callVoidFunc)GetProcAddress(theApp.module, "CleanPropWindow")();
						SelectObject(current_object);
					}
				}

				//Message::Box("Apply 3");

				//cmd << "ApplyProps for vob 3 " << AHEX32((uint)current_object) << endl;

				//rx_name rx_rename



				if (lastName != name || vob->GetVobName().IsEmpty())
				{
					RecalcWPBBox(vob);

					if (auto wp = dynamic_cast<zCVobWaypoint*>(vob))
					{
						cmd << "Rename WP: " << lastName << " -> " << name << endl;

						if (wpObj)
						{
							wpObj->SetName(name);
						}

					}

					if (auto pKey = dynamic_cast<zCCamTrj_KeyFrame*>(vob))
					{
						if (pKey->cscam)
						{
							int index = - 1;

							if (pKey->type == KF_CAM)
							{
								index = pKey->cscam->SearchCamKey(pKey);

								//cmd << "Rename: " << index << " all: " << pKey->cscam->GetNumCamKeys() << endl;
								if (index != -1)
								{
									camMan.OnRenameSplineKey(index, name);
								}
									
							}
							else
							{
								index = pKey->cscam->SearchTargetKey(pKey);

								if (index != -1)
								{
									camMan.OnRenameTargetKey(index, name);
								}
							}
								
							
						}
					}

					auto updateName = (onUpdateVobName)GetProcAddress(theApp.module, "UpdateVobName");
					Stack_PushString(GetVobName(vob));
					updateName((uint)vob);
				}

				// update triggerTarget
				if (vob)
				{
					auto cleanTriggerForm = (voidFuncPointer)GetProcAddress(theApp.module, "CleanTriggerForm");
					cleanTriggerForm();

					//cmd << "Update TriggerTarget" << endl;

					SetMover();
				}
				
				// forcely apply bbox size for light
				if (auto pLight = vob->CastTo<zCVobLight>())
				{
					pLight->SetRange(pLight->lightData.range, 1);
				}
				//Message::Box("Apply 4");

				//cmd << "ApplyProps for vob 4 " << AHEX32((uint)current_object) << endl;


				CALL_OnApplyDataToVob(vob);

			}

			//vob->SetPositionWorld(vob->GetPositionWorld());

		}

		SetChangesWereMade(true);
		//Message::Box("Apply 5");
		//cmd << "ApplyProps for vob 5 " << AHEX32((uint)current_object) << endl;
	}


	void SpacerApp::BlockMouseClick(int time)
	{
		mouseClicksBlockedTime = time;
	}

	bool SpacerApp::IsClicksBlocked()
	{
		return mouseClicksBlockedTime > 0;
	}

	void SpacerApp::PlayMusic(CString name)
	{
		zmusic->Stop();
		zmusic->PlayThemeByScript(name, 0, NULL);
	}

	int SpacerApp::GetLightPresetIdx(const char* presetName)
	{
		for (int i = 0; i < zCVobLight::lightPresetList.GetNumInList(); ++i)
		{
			zCVobLightPreset* preset = zCVobLight::lightPresetList[i];

			if (preset->presetName == presetName)
				return i;
		}

		return -1;
	}

	void SpacerApp::UpdateLightPresetData(zCVobLightData& lightData)
	{
		lightData.isStatic = Stack_PeekBool();
		lightData.lightQuality = Stack_PeekInt();
		lightData.SetRange(Stack_PeekInt(), TRUE);

		lightData.colorAniList.EmptyList();
		int colorAniListCount = Stack_PeekInt();
		if (colorAniListCount > 0)
		{
			if (colorAniListCount != 1)
			{
				for (int i = 0; i < colorAniListCount; ++i)
					lightData.colorAniList.InsertAtPos(zCOLOR::FromARGB(Stack_PeekInt()), 0);

				lightData.lightColor = lightData.colorAniList[0];
			}
			else
				lightData.lightColor = zCOLOR::FromARGB(Stack_PeekInt());
		}

		lightData.colorAniFPS = Stack_PeekFloat();
		lightData.colorAniSmooth = Stack_PeekBool();

		lightData.rangeAniScaleList.EmptyList();
		int rangeAniScaleListCount = Stack_PeekInt();
		for (int i = 0; i < rangeAniScaleListCount; ++i)
			lightData.rangeAniScaleList.InsertAtPos(Stack_PeekFloat(), 0);

		lightData.rangeAniFPS = Stack_PeekFloat();
		lightData.rangeAniSmooth = Stack_PeekBool();
	}

	void SpacerApp::UpdateLightPresetView(zCVobLightData& lightData)
	{
		Stack_PushBool(lightData.rangeAniSmooth);
		Stack_PushFloat(lightData.rangeAniFPS);

		int rangeAniScaleListCount = lightData.rangeAniScaleList.GetNumInList();
		for (int j = rangeAniScaleListCount - 1; j >= 0; --j)
			Stack_PushFloat(lightData.rangeAniScaleList[j]);

		Stack_PushInt(rangeAniScaleListCount);

		Stack_PushBool(lightData.colorAniSmooth);
		Stack_PushFloat(lightData.colorAniFPS);

		int colorAniListCount = lightData.colorAniList.GetNumInList();
		if (colorAniListCount != 0)
		{
			for (int j = colorAniListCount - 1; j >= 0; --j)
				Stack_PushInt(lightData.colorAniList[j].GetARGBDword());

			Stack_PushInt(colorAniListCount);
		}
		else
		{
			Stack_PushInt(lightData.lightColor.GetARGBDword());
			Stack_PushInt(1);
		}

		Stack_PushInt(lightData.rangeBackup);
		Stack_PushInt(lightData.lightQuality);
		Stack_PushBool(lightData.isStatic);

		(callVoidFunc)GetProcAddress(theApp.module, "UpdateLightPresetView")();
	}

	void SpacerApp::AddVobToFavorite(zCVob* pVob)
	{
		if (pVob)
		{
			Stack_PushUInt((uint)pVob);
			(callUIntFunc)GetProcAddress(theApp.module, "AddVobToFastList")();
		}
	}


	void SpacerApp::CreateVobSpacerCameraStartPos()
	{

		auto pickMode = theApp.GetPickMode();

		if (pickMode != SWM_VOBS)
		{
			print.PrintRed(GetLang("WRONG_NOT_VOB_MOD"));
			return;
		}

		auto pVob = ogame->GetWorld()->SearchVobByName("VOB_SPACER_CAMERA_START");

		if (pVob)
		{

			if (GetSelectedVob())
			{
				SetSelectedVob(NULL, "CreateVobSpacerCameraStartPos");
			}


			theApp.SetSelectedVob(pVob, "CreateVobSpacerCameraStartPos");


			zCVob* movvob = ogame->GetCamera()->connectedVob;

			zVEC3 vob_pos = pVob->GetPositionWorld();
			zVEC3 cam_vec = movvob->GetAtVectorWorld();



			movvob->SetPositionWorld(vob_pos - cam_vec * (float)400);


			auto onSelect = (onSelectVob)GetProcAddress(theApp.module, "OnSelectVob");
			onSelect((int)theApp.pickedVob);

			print.PrintRed(GetLang("ERR_VOB_EXISTS"));
		}
		else
		{
			if (GetSelectedVob())
			{
				SetSelectedVob(NULL, "CreateVobSpacerCameraStartPos");
			}

			zCVob* newvob = dynamic_cast<zCVob*>(zCObject::CreateNewInstance("zCVob"));


			if (newvob)
			{
				newvob->SetVobName("VOB_SPACER_CAMERA_START");

				zVEC3 pos = ogame->GetCamera()->connectedVob->GetPositionWorld();
				zVEC3 dir = ogame->GetCamera()->connectedVob->GetAtVectorWorld().Normalize();


				

				InsertIntoWorld(newvob, NULL);

				theApp.selectNextVobForce = true;


				pos = zVEC3(0, 100, 0);

				newvob->SetPositionWorld(pos + dir * 50);
				newvob->SetHeadingWorld(pos);


				newvob->Release();


				theApp.SetSelectedVob(newvob, "CreateNewVob");


			}
			
		}
	}

	// update matrix after we change vob matrix via controls
	void SpacerApp::UpdateMatrix::UpdateTimers()
	{
		if (!active)
		{
			return;
		}

		if (!theApp.GetSelectedVob())
		{
			//print.PrintRed("NULL VOB");
			ResetMatrixUpdate();
			return;
		}

		timeSince -= ztimer->frameTimeFloat;

		if (timeSince < 0) timeSince = 0;

		if (timeSince == 0)
		{
			CallUpdate();
			ResetMatrixUpdate();
		}
	}

	void SpacerApp::UpdateMatrix::CallUpdate()
	{

		auto pVob = theApp.GetSelectedVob();

		if (pVob != lastSelectedVob || !lastSelectedVob || !theApp.GetSelectedVob())
		{
			//print.PrintRed("BAD VOB!!!");
			return;
		}

		theApp.SelectObject(pVob, true, true);
		
	}


	void SpacerApp::SetChangesWereMade(bool value)
	{
		changesAfterAutoSaveWereMade = value;

		if (changesWereMade == value)
		{
			return;
		}

		changesWereMade = value;

		if (value)
		{
			PrintInfoWinMessage(GetLang("COMMON_CHANGES_WERE_MADE"), "#FF0000");
		}
	}
	
	bool SpacerApp::GetChangesWereMade()
	{
		return changesWereMade;
	}

	void SpacerApp::ToggleNoGrass()
	{
		nograss.hideActive = !nograss.hideActive;
		nograss.SetPercentFromSettings(true);
	}
}
