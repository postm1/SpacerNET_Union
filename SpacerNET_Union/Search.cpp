

// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {
	// Add your code here . . .

	const zSTRING	LIST_SEP = "----------";
	const zSTRING	LIST_ABSTRACT = "[abstract class]";
	const zSTRING	LIST_CORRUPT = "[corrupt class]";
	const zSTRING	LIST_SCRIPTED = "(scripted)";
	const char		LIST_PREFIX = '.';
	const char		LIST_POSTFIX = ' ';

	// Classes forbidden for conversion: vobs of these classes (and their
	// subclasses) can neither be a conversion source nor a conversion target.
	static bool IsConvertForbiddenClass(zCClassDef* classDef)
	{
		static const char* forbidden[] = {
			"zCZone",
			"zCVobWaypoint",
			"zCVobSpot",
			"zCVobStartpoint",
			"zCVobLight",
			"zCCSCamera",
			"zCCamTrj_KeyFrame",
			"oCDummyVobGenerator",
			"oCVisualFX",
			"zCEarthquake",
			"zCMusicControler",
			"zCVobLensFlare",
			"zCVobScreenFX",
			"zCVobStair",
			"zCTouchAnimate",
			"zCTouchAnimateSound",
			"zCTouchDamage",
			"zCVobLevelCompo",
		};

		if (!classDef)
		{
			return false;
		}

		// walk the hierarchy up: subclasses of a forbidden class are forbidden too
		for (zCClassDef* cd = classDef; cd != NULL; cd = cd->GetBaseClassDef())
		{
			for (int i = 0; i < (int)(sizeof(forbidden) / sizeof(forbidden[0])); i++)
			{
				if (cd->GetClassName_() == forbidden[i])
				{
					return true;
				}
			}
		}

		return false;
	}

	

	std::map<CString, SearchVobEntry> searchEntries;
	bool regExOn = false;

	// conversion debug log counter: log the first N vobs in detail,
	// the rest only in aggregate (otherwise the console overflows)
	int convertDbgCount = 0;
	const int CONVERT_DBG_LIMIT = 3;

	void SpacerApp::SearchSelectVob(zCVob* pickedVob)
	{
		if (!pickedVob || dynamic_cast<zCVobLevelCompo*>(pickedVob))
		{
			// dialog leer
			search.cur_vob = NULL;
			search.cur_vob_convert = NULL;
			Stack_PushString("");
		}
		else
		{

			zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
			arch->SetStringEOL(zSTRING("\n"));
			arch->WriteObject(pickedVob);
			zSTRING archBuffer;
			arch->GetBufferString(archBuffer);

			Stack_PushString(archBuffer);

			arch->Close();
			zRELEASE(arch);

		}
	}

	void SpacerApp::SearchFillVobClass(CString vobClass, bool isNewType)
	{
		bool debug = false; // debug output to console

		if (isNewType)
		{

			if (search.cur_vob_convert)
			{
				zRELEASE(search.cur_vob_convert);
			}

			search.cur_vob_convert = (zCVob*)zCObject::CreateNewInstance(vobClass);

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass: set target class='" << vobClass.ToChar()
					<< "' cur_vob_convert=" << (int)search.cur_vob_convert << endl;

			// important: SearchSelectVob(NULL) clears both search.cur_vob and
			// search.cur_vob_convert - do not call it for an empty/uncreatable class,
			// otherwise the original search class gets destroyed
			if (search.cur_vob_convert)
				SearchSelectVob(search.cur_vob_convert);
			else
				Stack_PushString("");
		}
		else
		{
			if (search.cur_vob)
			{
				zRELEASE(search.cur_vob);
			}

			search.cur_vob = (zCVob*)zCObject::CreateNewInstance(vobClass);

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass: set source class='" << vobClass.ToChar()
					<< "' cur_vob=" << (int)search.cur_vob << endl;

			if (search.cur_vob)
				SearchSelectVob(search.cur_vob);
			else
				Stack_PushString("");
		}



	}

	CString Characters(char ch, int anzahl)
	{
		CString newStr = "";
		for (int i = 0; i < anzahl; i++)
		{
			newStr += ch;
		}
		return newStr;
	}


	void BuildClassHierarchySearch(zCClassDef *parentClassDef, int depth)
	{
		static auto callFunc = (callVoidFunc)GetProcAddress(theApp.module, "AddSubClassConvert");

		depth++;
		CString baseName;
		CString s;


		for (int i = 0; i < zCClassDef::GetNum(); i++)
		{
			zCClassDef* classDef = zCClassDef::GetClassDefByIndex(i);

			if (classDef->GetBaseClassDef() == parentClassDef) {

				// forbidden classes are not offered as conversion targets;
				// their subclasses are forbidden too, so do not recurse
				if (IsConvertForbiddenClass(classDef))
				{
					continue;
				}

				zBOOL baseOK;
				if (classDef->GetBaseClassDef())
				{
					baseName = A classDef->GetBaseClassDef()->GetClassName_();
baseOK = (baseName == A classDef->GetBaseClassName());
				}
				else {
				baseOK = (classDef->GetBaseClassName() == "NULL");
				};

				s = A classDef->GetClassName_();
				if (!baseOK) s = s + A LIST_POSTFIX + A LIST_CORRUPT;

				if (classDef->IsAbstractClass()) s = s + A LIST_POSTFIX + A LIST_ABSTRACT;
				if (classDef->IsScriptedClass()) s = s + A LIST_POSTFIX + A LIST_SCRIPTED;

				s = A Characters(LIST_PREFIX, depth * 2 - 2) + s;


				Stack_PushString(s);
				callFunc();

				BuildClassHierarchySearch(classDef, depth);
			};
		};
	}

	void SpacerApp::SearchGetSubClasses(CString className)
	{

		static auto callFunc = (callVoidFunc)GetProcAddress(theApp.module, "AddSubClassConvert");

		if (search.cur_vob)
		{
			int c = 0;
			zBOOL found = FALSE;
			zCClassDef* vobClass = 0;
			while (c < zCClassDef::GetNum() && !found)
			{
				vobClass = zCClassDef::GetClassDefByIndex(c);
				found = zBOOL(A vobClass->GetClassName_() == className);
				if (!found) c++;
			}

			if (found)
			{
				int entryCount = 0;

				// the class itself: skip if forbidden for conversion
				if (!IsConvertForbiddenClass(vobClass))
				{
					Stack_PushString(vobClass->GetClassName_());
					callFunc();
					entryCount++;
				}

				Stack_PushString("--------up-classing-------");
				callFunc();
				entryCount++;

				int count = 0;
				zCClassDef* classDef = vobClass;
				while (classDef && classDef != zCVob::classDef)
				{
					classDef = classDef->GetBaseClassDef();
					if (classDef) count++;
				};

				int ins_pos = entryCount;
				classDef = vobClass;
				CString s;
				while (classDef && classDef != zCVob::classDef)
				{
					classDef = classDef->GetBaseClassDef();
					if (classDef)
					{
						count--;

						// forbidden base classes are not offered as targets
						if (IsConvertForbiddenClass(classDef))
						{
							continue;
						}

						s = Characters(LIST_PREFIX, count * 2) + A classDef->GetClassName_();
						if (classDef->IsAbstractClass()) s = s + A LIST_ABSTRACT;

						entryCount++;
						Stack_PushString(s);
						callFunc();
					}
				}

				Stack_PushString("--------down-classing-------");
				callFunc();

				BuildClassHierarchySearch(vobClass, 1);
			}

		}
	}

	zCArray<zCVob*> resultFound;
	zCVob* currentConvertVob = NULL;
	zCVob* currentConvertNewVob = NULL;

	// Split an ASCII_PROPS dump into lines ('\r' is dropped)
	static void SplitArchiveLines(const std::string& buf, std::vector<std::string>& lines)
	{
		lines.clear();
		std::string line;

		for (size_t i = 0; i < buf.size(); i++)
		{
			if (buf[i] == '\n')
			{
				lines.push_back(line);
				line.clear();
			}
			else if (buf[i] != '\r')
			{
				line += buf[i];
			}
		}

		if (!line.empty())
		{
			lines.push_back(line);
		}
	}

	// Property line format: "<indent>name=type:value"
	// Returns false for structural lines (chunk headers, group markers, etc.)
	static bool ParseArchivePropLine(const std::string& line, std::string& name, size_t& valueStart)
	{
		if (line.empty() || line[0] == '[')
		{
			return false;
		}

		size_t eq = line.find('=');
		if (eq == std::string::npos)
		{
			return false;
		}

		size_t colon = line.find(':', eq);
		if (colon == std::string::npos)
		{
			return false;
		}

		std::string type = line.substr(eq + 1, colon - eq - 1);
		if (type == "groupBegin" || type == "groupEnd")
		{
			return false;
		}

		name = line.substr(0, eq);

		// drop leading indent
		size_t start = name.find_first_not_of(" \t");
		if (start == std::string::npos)
		{
			return false;
		}

		name = name.substr(start);
		valueStart = colon + 1;

		return true;
	}

	// Fill name -> value map from a dump; the first occurrence of a name wins
	static void BuildArchiveValueMap(const std::vector<std::string>& lines, std::map<std::string, std::string>& values)
	{
		values.clear();

		for (size_t i = 0; i < lines.size(); i++)
		{
			std::string name;
			size_t valueStart = 0;

			if (!ParseArchivePropLine(lines[i], name, valueStart))
			{
				continue;
			}

			if (values.find(name) == values.end())
			{
				values[name] = lines[i].substr(valueStart);
			}
		}
	}




	void SpacerApp::PrepareSearchEntries(int regExOnFromUI)
	{
		searchEntries.clear();
		regExOn = regExOnFromUI;
		//cmd << "=== PrepareSearchEntries. Regex: " << regExOn << endl;
	}

	void SpacerApp::AddSearchEntry(CString fieldName, CString groupName, TPropEditType type, CString value, TSearchNumberType numberSearchType, int checkMoreThanZero)
	{
		SearchVobEntry newEntry;

		newEntry.fieldName = fieldName;
		newEntry.groupName = groupName;
		newEntry.type = type;
		newEntry.value = value;
		newEntry.patternSearch = std::regex(value, std::regex_constants::icase | std::regex_constants::optimize);
		newEntry.fastCheckValueInt = 0;
		newEntry.fastCheckValueFloat = 0.0f;
		newEntry.numberSearchType = numberSearchType;
		newEntry.checkMoreThanZero = checkMoreThanZero;

		// if we have bool or int, just convert input value (string) for real value (int) for fast checking in future
		if (type == PETbool || type == PETint || type == PETenum)
		{
			newEntry.fastCheckValueInt = newEntry.value.ToInt32();
		}
		else if (type == PETfloat)
		{
			newEntry.fastCheckValueFloat = newEntry.value.ToReal32();
		}
		
		/*cmd << fieldName << " | " << groupName << " | TPropEditType: " << type 
			<< " | Value: " << value 
			<< " | FastValueInt: " << newEntry.fastCheckValueInt
			<< " | FastValueFloat: " << newEntry.fastCheckValueFloat
			<< " | numberSearchType: " << newEntry.numberSearchType
			<< " | checkMoreThanZero: " << newEntry.checkMoreThanZero
			<< endl;*/
		

		searchEntries[fieldName] = newEntry;
	}

	bool SpacerApp::FastSearchVob_String(SearchVobEntry& entry, std::string value)
	{
		std::string valueSearch = entry.value;

		if (regExOn)
		{
			if (!std::regex_search(value, entry.patternSearch))
			{
				return false;
			}
		}
		else
		{
			//cmd << "'" << vobName.c_str() << "' | '" << valueSearch.c_str() << "'" << endl;

			if (value != valueSearch)
			{
				return false;
			}
		}

		return true;
	}

	bool SpacerApp::FastSearch_CheckIntValue(SearchVobEntry& entry, int& value)
	{
		if (entry.numberSearchType == TS_EQUALS)
		{
			if (value != entry.fastCheckValueInt)
			{
				return false;
			}
		}
		// <=
		else if (entry.numberSearchType == TS_LESSTHAN)
		{

			if (value >= entry.fastCheckValueInt ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}
		//>=
		else if (entry.numberSearchType == TS_MORETHAN)
		{

			if (value < entry.fastCheckValueInt ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}

		return true;
	}

	bool SpacerApp::FastSearch_CheckFloatValue(SearchVobEntry& entry, float& value)
	{
		if (entry.numberSearchType == TS_EQUALS)
		{
			if (value != entry.fastCheckValueFloat)
			{
				return false;
			}
		}
		// <=
		else if (entry.numberSearchType == TS_LESSTHAN)
		{

			if (value >= entry.fastCheckValueFloat ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}
		//>=
		else if (entry.numberSearchType == TS_MORETHAN)
		{

			if (value < entry.fastCheckValueFloat ||
				(entry.checkMoreThanZero && value <= 0))
			{
				return false;
			}
		}

		return true;
	}

	// Fast checking of MOST usable fields in Search
	bool SpacerApp::SearchHandleVobByFastMethod(zCVob*& vob, int selectedCount, int fastSearchTypeMask)
	{
		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_NAME) != 0)
		{
			auto& entry = searchEntries["vobName"];
			std::string value = vob->GetVobName();

			if (!FastSearchVob_String(entry, value))
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_VISUAL) != 0)
		{
			auto& entry = searchEntries["visual"];
			std::string value = vob->GetVisual() ? vob->GetVisual()->GetVisualName() : "";

			if (!FastSearchVob_String(entry, value))
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_SHOW_VISUAL) != 0)
		{
			auto& entry = searchEntries["showVisual"];
			
			if (vob->showVisual != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_CD_STATIC) != 0)
		{
			auto& entry = searchEntries["cdStatic"];

			if (vob->collDetectionStatic != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_CD_DYNYAMIC) != 0)
		{
			auto& entry = searchEntries["cdDyn"];

			if (vob->collDetectionDynamic != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_STATIC_VOB) != 0)
		{
			auto& entry = searchEntries["staticVob"];

			if (vob->staticVob != entry.fastCheckValueInt)
			{
				return false;
			}
		}
#if ENGINE >= Engine_G2


		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_ANI_MODE) != 0)
		{
			auto& entry = searchEntries["visualAniMode"];

			if (vob->m_AniMode != entry.fastCheckValueInt)
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_ANI_MODE_STR) != 0)
		{
			auto& entry = searchEntries["visualAniModeStrength"];

			if (!FastSearch_CheckFloatValue(entry, vob->m_aniModeStrength))
			{
				return false;
			}
		}

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_FAR_CLIP_ZSCALE) != 0)
		{
			auto& entry = searchEntries["vobFarClipZScale"];

			if (!FastSearch_CheckFloatValue(entry, vob->m_fVobFarClipZScale))
			{
				return false;
			}
		}
#endif

		if ((fastSearchTypeMask & FAST_SEARCH_FIELD_VISUAL_CAM_ALIGN) != 0)
		{
			auto& entry = searchEntries["visualCamAlign"];

			if (vob->visualCamAlign != entry.fastCheckValueInt)
			{
				return false;
			}
		}


		resultFound.Insert(vob);
		return true;

	}

	bool SpacerApp::SearchHandleVob(zCVob*& vob, int selectedCount, int fastSearchTypeMask)
	{

		static auto compare = (compareVobs)GetProcAddress(theApp.module, "CompareVobs");
		static auto compareByNameOrVisual = (compareVobs)GetProcAddress(theApp.module, "CompareByNameOrVisual");

		if (!vob) return false;

		//if fastSearchTypeMask exists => Fast search
		if (fastSearchTypeMask > 0)
		{
			return SearchHandleVobByFastMethod(vob, selectedCount, fastSearchTypeMask);
			
			/*Stack_PushString(vobName);
			Stack_PushString(visualName);

			if (compareByNameOrVisual())
			{
				resultFound.Insert(vob);
				return true;
			}*/
		}

		zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
		arch->SetStringEOL(zSTRING("\n"));
		arch->WriteObject(vob);
		zSTRING archBuffer;
		arch->GetBufferString(archBuffer);

		Stack_PushString(archBuffer);

		arch->Close();
		zRELEASE(arch);

		

		if (compare())
		{
			resultFound.Insert(vob);
		}

		return true;
	}

	void SpacerApp::SearchDoConvert(CString prop)
	{
		currentConvertNewVob = NULL;

		bool debug = false; // debug output to console
		const bool dbg = debug && convertDbgCount < CONVERT_DBG_LIMIT;
		convertDbgCount++;

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: enter. cur_vob_convert=" << (int)search.cur_vob_convert
				<< " prop.len=" << prop.Length() << endl;

		// target class not selected -> nothing to convert to
		if (!search.cur_vob_convert)
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - cur_vob_convert == NULL (целевой класс не выбран)" << endl;
			return;
		}

		zCClassDef* targetClass = search.cur_vob_convert->GetClassDef();
		if (!targetClass || targetClass->IsAbstractClass())
		{
			if (dbg)
			{
				cmd << "[CONVERT] SearchDoConvert: EXIT - targetClass=" << (int)targetClass;
				if (targetClass) cmd << " abstract=" << (int)targetClass->IsAbstractClass();
				cmd << endl;
			}
			return;
		}

		// forbidden target class -> refuse conversion
		if (IsConvertForbiddenClass(targetClass))
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - target class forbidden: "
					<< targetClass->GetClassName_().ToChar() << endl;
			return;
		}

		// forbidden source vob class -> refuse conversion (safety net; the
		// Convert branch of SearchFillVobClass already skips such vobs)
		if (currentConvertVob && IsConvertForbiddenClass(currentConvertVob->_GetClassDef()))
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - source vob class forbidden" << endl;
			return;
		}

		zCVob* newVob = (zCVob*)zCObject::CreateNewInstance(targetClass->GetClassName_());
		if (!newVob)
		{
			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: EXIT - CreateNewInstance(" << targetClass->GetClassName_().ToChar() << ") == NULL" << endl;
			return;
		}

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: target=" << targetClass->GetClassName_().ToChar()
				<< " newVob=" << (int)newVob << endl;

		// property dump of the new vob (target class structure)
		zCArchiver* archW = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
		archW->SetStringEOL(zSTRING("\n"));
		archW->WriteObject(newVob);
		zSTRING newBuf;
		archW->GetBufferString(newBuf);
		archW->Close();
		zRELEASE(archW);

		std::vector<std::string> newLines;
		SplitArchiveLines(newBuf.ToChar(), newLines);

		// values from the old vob dump (with overrides from the UI)
		std::vector<std::string> oldLines;
		SplitArchiveLines(prop.ToChar(), oldLines);

		std::map<std::string, std::string> oldValues;
		BuildArchiveValueMap(oldLines, oldValues);

		// transfer values by name into the target class structure
		std::string result;

		for (size_t i = 0; i < newLines.size(); i++)
		{
			std::string line = newLines[i];
			std::string name;
			size_t valueStart = 0;

			if (ParseArchivePropLine(line, name, valueStart))
			{
				auto it = oldValues.find(name);

				if (it != oldValues.end())
				{
					line = line.substr(0, valueStart) + it->second;
				}
			}

			result += line + "\n";
		}

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: transfer oldValues=" << (int)oldValues.size()
				<< " newLines=" << (int)newLines.size() << " result.len=" << (int)result.length() << endl;

		zCBuffer zbuf((void*)result.c_str(), (unsigned long)result.length());

		zCArchiver* arch = zarcFactory->CreateArchiverRead(&zbuf, 0);
		arch->SetStringEOL(zSTRING("\n"));
		arch->ReadObject(newVob);
		arch->Close();
		zRELEASE(arch);

		// Visual property transfer (zCDecal etc.): the old dump contains the
		// nested visual (zCVob::Archive -> WriteObject("visual", ...)), but the
		// new vob structure has no visual, so the visual is recreated by name
		// with default values. Merge by name from the old dump into the
		// already created visual.
		if (currentConvertVob && currentConvertVob->GetVisual() && newVob->GetVisual())
		{
			zCArchiver* archNewVis = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
			archNewVis->SetStringEOL(zSTRING("\n"));
			archNewVis->WriteObject(newVob->GetVisual());
			zSTRING newVisBuf;
			archNewVis->GetBufferString(newVisBuf);
			archNewVis->Close();
			zRELEASE(archNewVis);

			std::vector<std::string> newVisLines;
			SplitArchiveLines(newVisBuf.ToChar(), newVisLines);

			std::string visResult;

			for (size_t i = 0; i < newVisLines.size(); i++)
			{
				std::string line = newVisLines[i];
				std::string name;
				size_t valueStart = 0;

				if (ParseArchivePropLine(line, name, valueStart))
				{
					auto it = oldValues.find(name);

					if (it != oldValues.end())
					{
						line = line.substr(0, valueStart) + it->second;
					}
				}

				visResult += line + "\n";
			}

			zCBuffer zbufVis((void*)visResult.c_str(), (unsigned long)visResult.length());

			zCArchiver* archVis = zarcFactory->CreateArchiverRead(&zbufVis, 0);
			archVis->SetStringEOL(zSTRING("\n"));
			archVis->ReadObject(newVob->GetVisual());
			archVis->Close();
			zRELEASE(archVis);

			if (dbg)
				cmd << "[CONVERT] SearchDoConvert: visual transfer done. visual="
					<< (int)newVob->GetVisual() << endl;
		}

		currentConvertNewVob = newVob; // creation ref; the world will take its own

		if (dbg)
			cmd << "[CONVERT] SearchDoConvert: DONE currentConvertNewVob=" << (int)currentConvertNewVob << endl;
	}

	bool SpacerApp::SearchHandleConvert(zCVob*& vob)
	{
		static auto convert = (compareVobs)GetProcAddress(theApp.module, "ConvertVobs");

		if (!vob) return false;

		bool debug = false; // debug output to console
		bool timing = false; // timing output to console (diagnosing slow conversion)
		const bool dbg = debug && convertDbgCount < CONVERT_DBG_LIMIT;

		DWORD t0 = GetTickCount();

		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: vob=" << (int)vob
				<< " class=" << vob->_GetClassDef()->GetClassName_().ToChar() << endl;

		zCArchiver* arch = zarcFactory->CreateArchiverWrite(zARC_MODE_ASCII_PROPS, 0, 0);
		arch->SetStringEOL(zSTRING("\n"));
		arch->WriteObject(vob);
		zSTRING archBuffer;
		arch->GetBufferString(archBuffer);

		Stack_PushString(archBuffer);

		arch->Close();
		zRELEASE(arch);

		DWORD tDump = GetTickCount();

		currentConvertVob = vob;
		currentConvertNewVob = NULL;

		// the UI applies the overrides and returns the result
		// via Extern_AddConvertVob -> SearchDoConvert
		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: ConvertVobs ptr=" << (int)convert << endl;
		convert();

		DWORD tUi = GetTickCount();

		bool result = false;

		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: after convert() currentConvertNewVob="
				<< (int)currentConvertNewVob << endl;

		if (currentConvertNewVob)
		{
			ExchangeConvertVobs(vob, currentConvertNewVob);
			zRELEASE(currentConvertNewVob);
			result = true;
		}

		DWORD tExchange = GetTickCount();

		currentConvertVob = NULL;

		if (timing)
			cmd << "[CONVERT] SearchHandleConvert: vob=" << (int)vob
				<< " dumpMs=" << (tDump - t0)
				<< " uiMs=" << (tUi - tDump)
				<< " exchangeMs=" << (tExchange - tUi)
				<< " totalMs=" << (tExchange - t0) << endl;

		if (dbg)
			cmd << "[CONVERT] SearchHandleConvert: result=" << (int)result << endl;

		return result;
	}

	// Replaces the vob with newVob in the world tree: same parent,
	// children, trafo and collisions move to the new vob
	void SpacerApp::ExchangeConvertVobs(zCVob* vob, zCVob* newVob)
	{
		bool debug = false; // debug output to console
		bool timing = false; // timing output to console (diagnosing slow conversion)

		DWORD t0 = GetTickCount();

		if (debug)
			cmd << "[XFER] Exchange: old=" << (int)vob << " new=" << (int)newVob << endl;

		if (!vob || !newVob || !vob->globalVobTreeNode)
		{
			if (debug)
				cmd << "[XFER] Exchange: EXIT early (old=" << (int)vob
					<< " new=" << (int)newVob << " node=" << (vob ? (int)vob->globalVobTreeNode : 0) << endl;
			return;
		}

		zCWorld* wld = vob->GetHomeWorld();
		if (!wld)
		{
			if (debug)
				cmd << "[XFER] Exchange: EXIT no world. old=" << (int)vob << endl;
			return;
		}

		zCTree<zCVob>* parentNode = vob->globalVobTreeNode->GetParent();

		if (debug)
			cmd << "[XFER] Exchange: old=" << (int)vob << " parentNode=" << (int)parentNode
				<< " parentVob=" << (parentNode && parentNode->GetData() ? (int)parentNode->GetData() : 0)
				<< " children=" << (vob->globalVobTreeNode->GetFirstChild() ? "yes" : "no") << endl;

		theApp.SetChangesWereMade(true);

		// insert the new vob in place of the old one
		if (parentNode)
		{
			wld->AddVobAsChild(newVob, parentNode);
		}
		else
		{
			wld->AddVob(newVob);
		}

		if (!newVob->globalVobTreeNode)
		{
			return; // not inserted; the old vob stays
		}

		DWORD tAdd = GetTickCount();

		// OnCreateVob (UI tree, restorator, events) was already called by the
		// zCBspTree::AddVob hook on AddVobAsChild/AddVob - do not call it again

		// move the children from the old vob to the new one (engine + UI sync)
		static auto updateParentRemoveNode = (updateParentVobRemoveNode)GetProcAddress(theApp.module, "UpdateParentRemoveNode");

		zCTree<zCVob>* iNode = vob->globalVobTreeNode->GetFirstChild();
		while (iNode)
		{
			zCTree<zCVob>* nextNode = iNode->GetNextChild();
			zCVob* childVob = iNode->GetData();

			if (childVob)
			{
				if (debug)
					cmd << "[XFER] Exchange: move child=" << (int)childVob
						<< " class=" << childVob->_GetClassDef()->GetClassName_().ToChar() << endl;

				wld->MoveVobSubtreeTo(childVob, newVob->globalVobTreeNode);

				if (updateParentRemoveNode)
				{
					updateParentRemoveNode((uint)childVob);
				}

				GetChildrenUpdateParent(childVob->globalVobTreeNode);
			}

			iNode = nextNode;
		}

		DWORD tChildren = GetTickCount();

		// delete the old vob (already without children)
		if (debug)
			cmd << "[XFER] Exchange: RemoveVob old=" << (int)vob << endl;

		RemoveVob(vob, false);

		if (timing)
			cmd << "[XFER] Exchange: old=" << (int)vob
				<< " addMs=" << (tAdd - t0)
				<< " childrenMs=" << (tChildren - tAdd)
				<< " removeMs=" << (GetTickCount() - tChildren)
				<< " totalMs=" << (GetTickCount() - t0) << endl;
	}

	static int Compare_VobNames(const void *arg1, const void *arg2)
	{
		zCVob* pVob1 = *((zCVob**)arg1);
		zCVob* pVob2 = *((zCVob**)arg2);

		//cmd << "Compare try: ";

		zSTRING name1 = pVob1->GetVobName();
		zSTRING name2 = pVob2->GetVobName();

		

		int result = strcmp(name1, name2);

		//cmd << name1 << ";" << name2 << " Result: " << result << endl;

		return result;

	}

	// Add the vob subtree (all descendants) to the processed list: RemoveVob
	// deletes the vob together with its subtree, later resultFound-loop
	// iterations must not dereference freed children (dangling pointers).
	static void AddSubtreeToProcessed(zCTree<zCVob>* node, Array<uint>& arr)
	{
		bool debug = false; // debug output to console

		int added = 0;

		for (zCTree<zCVob>* child = node->GetFirstChild(); child; child = child->GetNextChild())
		{
			if (child->GetData())
			{
				arr.Insert((uint)child->GetData());
				added++;
				AddSubtreeToProcessed(child, arr);
			}
		}

		if (debug)
			cmd << "[REMOVE] AddSubtreeToProcessed: added=" << added << endl;
	}

	int SpacerApp::SearchFillVobClass(bool derived, bool hasChildren, int type, int selectedCount, int fastSearchTypeMask, int matchNames, int searchOCItem, int radius)
	{
		static auto callFunc = (addToVobList)GetProcAddress(theApp.module, "AddSearchVobResult");
		static auto callFuncOnEnd = (callVoidFunc)GetProcAddress(theApp.module, "OnSearchResultEnd");

		
		int resultCount = 0;
		Array<uint> arr;


		//cmd << "SearchFillVobClass: derived " << derived << " hasChildren " << hasChildren << " type: " << type 
			//<< " sel: " << selectedCount << " onlyVisOrName: " << onlyVisualOrName << endl;

		SearchVobType searchType = (SearchVobType)type;

		zCArray<zCVob*> result;
		resultFound.DeleteList();


		zCVob* curTempVob = NULL;

		curTempVob = search.cur_vob;

		if (!curTempVob)
		{
			bool debug = false; // debug output to console

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass(search): EXIT - search.cur_vob == NULL (исходный класс не задан)" << endl;
			return 0;
		}


		exports.toggleUIElement(UIElementType::UI_LIST_SEARCH_RESULT, FALSE);

		//cmd << "Search: " << curTempVob->GetClassDef()->className << endl;

		ogame->GetWorld()->SearchVobListByClass(curTempVob->GetClassDef(), result, 0);

		if (derived)
		{
			ogame->GetWorld()->SearchVobListByBaseClass(curTempVob->GetClassDef(), result, 0);
		}

		std::unordered_set<zCVob*> pHashVobs;
		int dub = 0;


		for (int i = 0; i < result.GetNumInList(); i++)
		{
			auto pVob = result.GetSafe(i);

			// don't add SpacerNET vobs in search result
			if (IsSpacerVob(pVob))
			{
				continue;
			}

			auto it = pHashVobs.find(pVob);

			if (it == pHashVobs.end())
			{
				pHashVobs.insert(pVob);
			}
			else
			{
				//cmd << "Found dublicate: " << (dub++) << endl;
			}
		}

		result.DeleteList();

		for (auto& entry : pHashVobs)
		{
			result.InsertEnd(entry);
		}


		//cmd << "result: " << result.GetNum() << endl;

		//result.RemoveDoubles();
		int num = result.GetNumInList();

		auto camPos = ogame->GetCameraVob()->GetPositionWorld();

		//cmd << "SearchWithRadius: " << radius << endl;
		
		Common::Map<CString, zCVob*> vobsNamesMap;
		zCArraySort<zCVob*> resultSorted;

		for (int i = 0; i < num; i++)
		{
			auto pVobCur = result[i];

			if (!pVobCur)continue;

			if (dynamic_cast<zCVobLevelCompo*>(pVobCur))	continue;
			if (pVobCur == ogame->GetCamera()->GetVob())	continue;

			

			// search for duplicate names
			if (matchNames)
			{
				

				auto name = pVobCur->GetVobName();

				if (name.Length() > 0)
				{
					auto& foundPair = vobsNamesMap[name];

					if (!foundPair.IsNull())
					{
						resultSorted.Insert(pVobCur);
						resultSorted.Insert(foundPair.GetValue());
					}
					else
					{
						vobsNamesMap.Insert(name, pVobCur);
					}

					
				}
				continue;
			}
		

			if (selectedCount > 0)
			{
				if (hasChildren)
				{
					if (result[i]->HasChildren())
					{
						SearchHandleVob(result[i], selectedCount, fastSearchTypeMask);
						
					}
				}
				else
				{
					SearchHandleVob(result[i], selectedCount, fastSearchTypeMask);
				}
				
			}
			else
			{
				if (hasChildren)
				{
					if (result[i]->HasChildren())
					{
						
						resultFound.Insert(result[i]);
						
					}
				}
				else
				{
					
					resultFound.Insert(result[i]);
					
					
				}
				
			}

		}

		//search by name of vob (item) in chests
		if (searchOCItem)
		{
			zCArray<zCVob*> pListMobCont;

			ogame->GetWorld()->SearchVobListByClass(oCMobContainer::classDef, pListMobCont, 0);

			zSTRING itemNameSearch = theApp.search.searchVobNameGlobal.Upper();

			if (itemNameSearch.Length() > 0)
			{
				for (int i = 0; i < pListMobCont.GetNumInList(); i++)
				{
					auto pVob = pListMobCont.GetSafe(i);

					if (pVob)
					{
						if (auto pCont = pVob->CastTo<oCMobContainer>())
						{
							if (pCont && pCont->contains.Upper().Contains(itemNameSearch))
							{
								resultFound.Insert(pVob);

							}
						}
					}


				}
			}

			
		}

		// look for duplicate vob names on the map
		if (matchNames && resultSorted.GetNumInList() > 0)
		{

			resultSorted.RemoveDoubles();

			//cmd << "found names: " << resultSorted.GetNumInList() << endl;

			

			if (resultSorted.GetNumInList() >= 2)
			{
				resultSorted.SetCompare(Compare_VobNames);

				resultSorted.BestSort();


				//cmd << "Sorting..." << endl;
			}
			
			resultFound.DeleteList();

			for (int i = 0; i < resultSorted.GetNumInList(); i++)
			{
				resultFound.InsertEnd(resultSorted[i]);

				//cmd << resultSorted[i]->GetVobName() << endl;
			}
		}

		// final found count (for the "vobs to process" report in the UI)
		theApp.search.lastFoundCount = resultFound.GetNum();

		// search
		if (searchType == SearchVobType::Search)
		{

			//RX_Begin(10);
			
			// sorting search result by vob names
			std::vector<std::pair<std::string, zCVob*>> vobsWithNames;
			vobsWithNames.reserve(resultFound.GetNumInList());
			
			for (int i = 0; i < resultFound.GetNumInList(); i++)
			{
				if (auto pVob = resultFound.GetSafe(i))
				{
					zSTRING name = GetVobName(pVob);
					vobsWithNames.emplace_back(name, pVob);
				}
				
			}

			resultFound.DeleteList();

			std::sort(vobsWithNames.begin(), vobsWithNames.end(),
				[](const auto& a, const auto& b) { return a.first < b.first; });

			
			for (size_t i = 0; i < vobsWithNames.size(); ++i) {
				resultFound.InsertEnd(vobsWithNames[i].second);
			}
		
			//RX_End(10);

			//cmd << "SORT: " << RX_PerfString(10) << endl;

			for (int i = 0; i < resultFound.GetNum(); i++)
			{
				zCVob* vob = resultFound[i];

				if (vob)
				{

					if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
					{
						continue;
					}

					zSTRING name = GetVobName(vob);

					if (searchOCItem)
					{
						if (auto pCont = vob->CastTo<oCMobContainer>())
						{
							std::string itemNameSearch = theApp.search.searchVobNameGlobal.Upper().ToChar();

							if (itemNameSearch.length() > 0)
							{
								std::string contains = pCont->contains.Upper().ToChar();


								name += " | [x" + Z GetAmountInContainer(contains, itemNameSearch) + "]";
							}
							
						}
					}
					

					Stack_PushString(name);

					callFunc((uint)vob);

					resultCount += 1;
				}


			}
		}

		if (searchType == SearchVobType::SearchSingleWP)
		{

			zCWayNet* waynet = ogame->GetWorld()->GetWayNet();

			if (waynet)
			{
				for (int i = 0; i < resultFound.GetNum(); i++)
				{
					zCVob* vob = resultFound[i];

					if (vob)
					{
						if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
						{
							continue;
						}

						if (auto curWp = vob->CastTo<zCVobWaypoint>())
						{
							if (auto realWp = waynet->GetWaypoint(curWp->GetVobName()))
							{
								if (realWp->GetNumberOfWays() == 0)
								{
									if (arr.SearchEqual((uint)vob) == Invalid)
									{
										Stack_PushString(GetVobName(vob));

										arr.Insert((uint)vob);

										callFunc((uint)vob);

										resultCount += 1;
									}
								}
								
							}
								
						}
					}
				}
			}
			
		}

		//convert
		if (searchType == SearchVobType::Convert)
		{
			bool debug = false; // debug output to console
			bool timing = false; // timing output to console (diagnosing slow conversion)

			theApp.SetSelectedVob(NULL);

			convertDbgCount = 0;

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass: Convert branch, resultFound="
					<< resultFound.GetNum() << " selectedCount=" << selectedCount
					<< " cur_vob_convert=" << (int)search.cur_vob_convert << endl;

			// report the found count to the UI BEFORE the conversion starts:
			// the "vobs to process" message must precede the conversion edits
			if (search.cur_vob_convert)
			{
				static auto callCountFunc = (callVoidFunc)GetProcAddress(theApp.module, "OnConvertVobsCount");

				if (callCountFunc)
				{
					Stack_PushInt(theApp.search.lastFoundCount);
					callCountFunc();
				}
			}

			DWORD tLoop = GetTickCount();

			// Suspend tree updates for the whole batch: per-vob OnVobRemove
			// forced a full TreeView repaint (~200 ms each) plus a dictionary
			// rebuild; the removal batch defers all UI work to one refresh at
			// the end (same pattern as the ReplaceVobTree branch below).
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

			// conversion in progress: the UI suppresses user action log messages
			// (parent change / vob inserted / vob removed) while this flag is set
			static auto convertModeFunc = (callVoidFunc)GetProcAddress(theApp.module, "OnConvertMode");

			if (convertModeFunc)
			{
				Stack_PushInt(1);
				convertModeFunc();
			}

			for (int i = 0; i < resultFound.GetNum(); i++)
			{
				zCVob* vob = resultFound[i];

				if (debug)
					cmd << "[CONVERT] loop i=" << i << " vob=" << (int)vob << endl;

				if (vob && arr.SearchEqual((uint)vob) == Invalid)
				{
					// forbidden for conversion (zCZone and subclasses, waypoints,
					// spots, lights, ...): such vobs are never converted;
					// log the skip with vob name + class so the player sees why
					if (IsConvertForbiddenClass(vob->_GetClassDef()))
					{
						PrintInfoWinMessage(GetLang("CONVERT_SKIP_FORBIDDEN_VOBS") + GetVobNameSafe(vob).ToChar());
						continue;
					}

					if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
					{
						continue;
					}

					//cmd << "Replace vob: " << GetVobName(vob) << endl;

					DWORD tVob = GetTickCount();

					if (SearchHandleConvert(resultFound[i]))
					{
						resultCount += 1;
					}

					if (timing)
						cmd << "[CONVERT] loop i=" << i << " vobMs=" << (GetTickCount() - tVob) << endl;

					arr.Insert((uint)vob);
				}

			}

			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

			if (convertModeFunc)
			{
				Stack_PushInt(0);
				convertModeFunc();
			}

			if (timing)
				cmd << "[CONVERT] SearchFillVobClass: Convert done, resultCount=" << resultCount
					<< " totalMs=" << (GetTickCount() - tLoop) << endl;

			if (debug)
				cmd << "[CONVERT] SearchFillVobClass: Convert done, resultCount=" << resultCount << endl;
		}


		if (searchType == SearchVobType::ReplaceVobTree)
		{
			theApp.SetSelectedVob(NULL);

			zSTRING path = theApp.search.replaceZenPath;
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

			for (int i = 0; i < resultFound.GetNum(); i++)
			{
				zCVob* vob = resultFound[i];

				// freed child of an already removed subtree: compare pointer
				// value only, no dereference
				if (!vob || arr.SearchEqual((uint)vob) != Invalid)
				{
					continue;
				}

				zCZone* isZone = dynamic_cast<zCZone*>(vob);

				if (!isZone)
				{

					if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
					{
						continue;
					}

					zMAT4 trafo = vob->trafoObjToWorld;

					zCVob* parentVob = 0;
					if (vob->globalVobTreeNode && vob->globalVobTreeNode->GetParent())
					{
						parentVob = vob->globalVobTreeNode->GetParent()->GetData();
					}

					zCVob* newvob = ogame->GetWorld()->MergeVobSubtree(path, parentVob, zCWorld::zWLD_LOAD_MERGE_ADD);

					if (newvob)
					{
						zBOOL lcddyn = newvob->GetCollDetDyn();
						zBOOL lcdstat = newvob->GetCollDetStat();
						newvob->SetCollDet(FALSE);
						newvob->SetTrafoObjToWorld(trafo);
						newvob->SetCollDetDyn(lcddyn);
						newvob->SetCollDetStat(lcdstat);

					}
					else
					{

					};

					if (newvob) // vob loeschen, wenn ersetzt
					{
						vob->SetDrawBBox3D(FALSE);
						arr.Insert((uint)vob);

						if (vob->globalVobTreeNode)
						{
							AddSubtreeToProcessed(vob->globalVobTreeNode, arr);
						}

						RemoveVob(vob);
						vob = NULL;
						resultCount++;
					}
				}

			}

			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
			//MessageBox(0, "Replace: " + A resultFound.GetNum(), 0, 0);
		}



		// remove
		if (searchType == SearchVobType::Remove)
		{

			//cmd << "All found: " << A resultFound.GetNum() << endl;

			theApp.SetSelectedVob(NULL);
			zCVob* vob = NULL;
			zCZone* isZone = NULL;


			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

			bool debug = false; // debug output to console

			for (int i = 0; i < resultFound.GetNum(); i++)
			{


				vob = resultFound[i];

				if (debug)
					cmd << "[REMOVE] loop i=" << i << " vob=" << (int)vob << endl;

				// freed child of an already removed subtree: compare pointer
				// value only, no dereference
				if (!vob || arr.HasEqual((uint)vob))
				{
					if (debug)
						cmd << "[REMOVE] loop i=" << i << " skip (null/processed)" << endl;
					continue;
				}

				isZone = dynamic_cast<zCZone*>(vob);

				if (!isZone && IsValidZObject(vob))
				{

					if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
					{
						continue;
					}

					//vob->SetDrawBBox3D(FALSE);
					arr.Insert((uint)vob);

					if (vob->globalVobTreeNode)
					{
						AddSubtreeToProcessed(vob->globalVobTreeNode, arr);
					}

					if (debug)
						cmd << "[REMOVE] loop i=" << i << " -> RemoveVob vob=" << (int)vob << endl;

					RemoveVob(vob);
					//vob->RemoveVobSubtreeFromWorld();

					if (debug)
						cmd << "[REMOVE] loop i=" << i << " -> RemoveVob done vob=" << (int)vob << endl;

					vob = NULL;
					resultCount += 1;
				}

				isZone = NULL;
				vob = NULL;
			}


			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);

			if (debug)
				cmd << "[REMOVE] branch done" << endl;
		}

		if (searchType == SearchVobType::DynColl)
		{
			theApp.SetSelectedVob(NULL);
			zCVob* vob = NULL;
			zCZone* isZone = NULL;

			for (int i = 0; i < resultFound.GetNum(); i++)
			{
				vob = resultFound[i];

				isZone = dynamic_cast<zCZone*>(vob);

				if (vob && !isZone && !arr.HasEqual((uint)vob) && IsValidZObject(vob))
				{
					if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
					{
						continue;
					}
					
					arr.Insert((uint)vob);
					vob->SetCollDetDyn(!vob->GetCollDetDyn());
					resultCount += 1;
				}

				isZone = NULL;
				vob = NULL;
			}
		}

		if (searchType == SearchVobType::Rename)
		{
			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, FALSE);

			int type = theApp.renameOptions.type;
			int startNum = theApp.renameOptions.startNumber;


			for (int i = 0; i < resultFound.GetNum(); i++)
			{
				if (auto vob = resultFound.GetSafe(i))
				{

					if (vob->CastTo<oCItem>())
					{
						continue;
					}

					if (radius != -1 && camPos.Distance(vob->GetPositionWorld()) > radius)
					{
						continue;
					}

					zSTRING lastName = vob->GetObjectName();

					zSTRING name = "";
					
					// empty name
					if (type == 1)
					{
						//do nothing

					}
					else if (type == 2)
					{
						name = theApp.renameOptions.allName;
					}
					else if (type == 3)
					{
						name = theApp.renameOptions.prefixName + Z (startNum++);
					}

					//protect waypoints when name is empty
					if (auto wp = dynamic_cast<zCVobWaypoint*>(vob))
					{
						if (type == 1)
						{
							continue;
						}
					}
					
					
					vob->SetVobName(name);
					resultCount += 1;

					RecalcWPBBox(vob);

					if (auto wp = dynamic_cast<zCVobWaypoint*>(vob))
					{
						wp->SetVobName(name);
						auto wpObj = ogame->GetWorld()->wayNet->GetWaypoint(lastName);

						if (wpObj)
						{
							wpObj->SetName(name);
						}
					}

					if (auto pKey = dynamic_cast<zCCamTrj_KeyFrame*>(vob))
					{
						if (pKey->cscam)
						{
							int index = -1;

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

			}

			



			theApp.exports.toggleUIElement(UI_ALL_VOBS_TREE_LIST, TRUE);
		}


		bool debug = false; // debug output to console

		if (debug)
			cmd << "[REMOVE] pre callFuncOnEnd" << endl;

		callFuncOnEnd();

		if (debug)
			cmd << "[REMOVE] post callFuncOnEnd" << endl;

		exports.toggleUIElement(UIElementType::UI_LIST_SEARCH_RESULT, TRUE);

		if (debug)
			cmd << "[REMOVE] SearchFillVobClass end, resultCount=" << resultCount << endl;

		//cmd << A resultCount << endl;
		return resultCount;
	}

	





}