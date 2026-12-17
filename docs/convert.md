# Конвертация вобов (VOB_SEARCH_TYPE1) — аналитика и план

Дата: 2026-12-15. Статус: реализация выполнена, **конвертация подтверждена в игре**
(54/54 вобов + оверрайд `focusName` из «Новый» для полей, отсутствующих в старой вобе).
Исправлены замечания UI (см. «Замечания после тестирования в игре»). Всё закоммичено
в ветке `convert` (движок + интерфейс), без push. Отладочные логи `[CONVERT]` оставлены
в коде под флагом `bool debug = false` в каждой функции (включать по месту отладки).

## Замечания после тестирования в игре (исправлены 2026-12-15)

1. **Ошибка «адрес-ключ уже есть в globalEntries» при конвертации.**
   Причина: хук `zCBspTree::AddVob` (`Spacer_Hooks.cpp:274-330`) при каждом добавлении
   вобы в мир (в т.ч. `zCWorld::AddVobAsChild` → `bspTree.AddVob`, zWorld.cpp:1904)
   **автоматически** вызывает `theApp.OnCreateVob(vob, ...)` → UI `OnVobInsert`.
   Явный вызов `theApp.OnCreateVob(newVob, false)` в `ExchangeConvertVobs` был
   повторным → дубль записи в `globalEntries`. **Исправлено:** явный вызов убран,
   за добавление в UI-дерево отвечает хук.
2. **Радиокнопки «Старый»/«Новый» висели поверх дерева классов.**
   **Исправлено:** перенесены правее `comboBoxSearchType` (пункт «Конвертировать»):
   `radioButtonConvertOld` (411,20), `radioButtonConvertNew` (478,20) в
   `ObjectsWin.Designer.cs`. Right-зона от x=411 свободна: `checkBoxAutoNumerate`
   (431,19) по умолчанию скрыт (`Visible=false` в `comboBoxSearchType_SelectedIndexChanged`).
3. **`ArgumentOutOfRangeException` в `treeViewSearchClass_AfterSelect` при загрузке локации.**
   Причина: рассинхрон — `radioButtonConvertNew.Checked`, а дерево только что заполнено
   полями старого класса (`FillClassFields` → `searchProps`, в конце ставит
   `SelectedNode = showFirst` → синхронный `AfterSelect`). Индекс из дерева шёл в
   `newProps[index]` → за границы. **Исправлено:** проверки границ + `prop == null → return`
   во всех 5 обработчиках, индексирующих `searchProps`/`newProps` по `node.Tag`:
   `treeViewSearchClass_AfterSelect`, `treeViewSearchClass_NodeMouseDoubleClick`,
   `comboBoxPropsEnumSearch_SelectedIndexChanged`, `textBoxSearchVobs_TextChanged`,
   `ChangeVecDataTextBox` (`ObjectsWin.cs`).
4. **После конвертации с активной «Новый» поиск («Искать») возвращал все вобы.**
   Причина: `button9_Click` считает `selectedCount` только по `searchProps`; если поля
   отмечались при «Новый», отметки уходили в `newProps` → `countSelected=0` → движок
   `SearchFillVobClass` входит в ветку «нет критериев» и вставляет все вобы. Кроме того
   `radioButtonConvertNew.Checked` оставался true после `ResetInterface()` (радиокнопки
   лишь скрывались). Кроме того дерево свойств оставалось пустым («Новый» без целевого
   класса очищает `treeViewSearchClass`), и класс приходилось выбирать вручную.
   **Исправлено:** `ObjectsWin.Reset()` (вызывается из `MainForm.ResetInterface()` при
   перезагрузке локации) теперь: (1) сбрасывает радиокнопку на «Старый» под флагом
   `dontUpdateConvertRadio` (guard в оба `CheckedChanged`, чтобы не триггерить хрупкий
   перелив `FillClassFields(clean=false)`); (2) вызывает
   `comboBoxSearchClass_SelectedIndexChanged(comboBoxSearchClass, null)` — штатный путь,
   который заполняет `searchProps`+дерево (`FillClassFields(clean=true)`) и обновляет
   `comboBoxSearchClassReplace`. Сброс режима (`comboBoxSearchType.SelectedIndex = 0`) в
   `Reset()` уже был. При инициализации (`isInit=false`) handler выходит рано — engine-вызовов нет.
   Дополнительно: в `comboBoxSearchType_SelectedIndexChanged` при переключении в режим
   «Искать» (индекс 0) радиокнопка тоже принудительно ставится на «Старый» + дерево
   поискового класса восстанавливается (тот же паттерн: `dontUpdateConvertRadio` + вызов
   `comboBoxSearchClass_SelectedIndexChanged`) — иначе после «Новый» из конвертации поиск
   читает `newProps` и не работает.
 5. **«Преобразовано вобов: 0» при конвертации (54 найдены, целевой класс oCMOB).**
   Причина (подтверждена логом `[CONVERT]`): при нажатии «Новый» с пустым комбобоксом
   целевого класса UI звал `Extern_GetClassFields(true)` с `""` → движок
   `CreateNewInstance("")` → NULL → `SearchSelectVob(NULL)`, а она обнуляет **оба**
   поля: `search.cur_vob_convert` И `search.cur_vob` (исходный класс поиска).
   Выбор oCMOB восстанавливал только целевой класс; `cur_vob` оставался NULL →
   `SearchFillVobClass(...)` делала ранний `return 0` до Convert-ветки.
   **Исправлено (2 уровня):**
   (1) движок — в `SearchFillVobClass` (обе ветки) `SearchSelectVob` не вызывается
   с NULL: при NULL-классе в стек кладётся `""`;
   (2) UI — во всех 4 обработчиках (`radioButtonConvertNew/Old_CheckedChanged`,
   `comboBoxSearchClassReplace_SelectedIndexChanged`, блок переключения режима)
   пустое имя класса в движок не отправляется.
   **Проверено в игре:** 54/54 вобов сконвертированы (лог `[CONVERT]`: полный путь
   `SearchHandleConvert → ConvertVobs → SearchDoConvert → ExchangeConvertVobs`,
   `resultCount=54`).
   Отладочные логи `[CONVERT]` (движок: первые 3 воба детально + итоги; UI:
   хронология выбора класса/режима/радио/цели) оставлены в коде под флагом
   `bool debug = false` в каждой функции.

  6. **Ошибка «адрес-ключ уже есть в globalEntries» при конвертации TGA→TGA (декали).**
    (2026-12-17) Причина: цикл конвертации идёт внутри `toggleUIElement(UI_ALL_VOBS_TREE_LIST,
    FALSE)` → `BeginVobRemovalBatch()`. В batch-режиме `OnVobRemove` только копит адреса в
    `pendingVobRemoves`, а запись остаётся в `globalEntries`; старый воб при этом освобождается
    (`zRELEASE` → `delete`). На следующей итерации `SearchDoConvert` → `CreateNewInstance`
    (тот же класс zCVob → тот же размер аллокации) получает из кучи ровно этот адрес →
    `OnVobInsert` видит `globalEntries.ContainsKey(vob) == true` → ошибка + `return` (новый воб
    не попадает в дерево, хотя в мире есть). Поэтому TGA→TGA (один класс/размер) ломается, а
    TGA→3DS (другой размер) — нет. Это не zCDecal: визуал тут ни при чём, дело в переиспользовании
    адреса кучей. **Исправлено (UI, `ObjTree.cs` → `OnVobInsert`):** если ключ есть, но адрес
    числится в `pendingVobRemoves` — это мёртвый воб, чей адрес переиспользован; чистим старую
    запись (`RemoveChildNodesRecursive(stale)` + `globalEntries.Remove(vob)`) и вставляем новый
    воб на его место, вместо ложной коллизии. Настоящая коллизия (адрес не в batch) по-прежнему
    даёт ошибку. Движок не менялся.

## Сборка и запуск

1. **C++ (движок, `SpacerNetUnion_h\SpacerNET_Union`)** — Visual Studio 2015 (v140, Windows XP
   toolset v140_xp), конфигурация **G2A Release**. Собирать через **sln** `SpacerNET_Union.sln`
   (корень репозитория), платформа решения — **x86** (маппится в Win32 проекта):
   ```
   "C:\Program Files (x86)\MSBuild\14.0\Bin\msbuild.exe" SpacerNET_Union.sln /p:Configuration="G2A Release" /p:Platform=x86
   ```
   Выход: `SpacerNetUnion_h\Bin\SpacerUnionNet.dll` — именно этот файл копирует
   `_MAKE_SPACER.cmd`. Если собирать `SpacerNET_Union.vcxproj` напрямую, DLL попадёт в
   `SpacerNET_Union\Bin\` и cmd скопирует в игру СТАРУЮ версию из корневого `Bin\`.
   Особенность проекта: все `*.cpp` (включая `Search.cpp`) включаются в `Interface.cpp`
   через `Headers.h`/`Sources.h` — отдельного `Search.obj` нет, всё компилируется в
   `Interface.obj`. Файл `Search.cpp` конвертирован CP1251 → UTF-8 с BOM (2 комментария).
2. **C# (интерфейс, `SpacerNET_Interface`)** — Visual Studio 2019, конфигурация Release.
   Выход: `SpacerNET_Interface\bin\x86\Release\SpacerUnionInterface.dll`.
   ```
   "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\msbuild.exe" SpacerNET_Interface.sln /p:Configuration=Release
   ```
3. **После сборки обеих DLL** запустить `K:\Games\Gothic 2 Spacer\System\_MAKE_SPACER.cmd`:
   копирует `SpacerUnionInterface.dll` и `SpacerUnionNet.dll` в
   `G:\Backup\gothic_work\AB_Project\SpacerNet\SYSTEM\AUTORUN\`, обновляет `SpacerNET.mod`
   и пересобирает VDF-скрипт через `GothicVDFS.exe`.
4. Далее проект запускается **вручную** (пользователем).

## Задача

Добавить режим «Конвертировать» (индекс 1 в `comboBoxSearchType`) в окно Search
(`ObjectsWin.cs`), не сломав остальные режимы. Эталон реализации — исходники
Gothic 2: `F:\Proj\Gothic_2_Src\G2_NR_SOURCE\g2addon\release`.

- Интерфейс: `K:\Documents\Visual Studio 2015\Projects\SpacerNET_Interface`
- Движок (наш): `K:\Documents\Visual Studio 2015\Projects\SpacerNetUnion_h\SpacerNET_Union`

## Что уже есть (заготовки)

### UI (`SpacerNET_Interface\Windows\ObjectsWin.cs`)

- `comboBoxSearchType` (инициализация ~строка 187):
  - 0 — Искать (`VOB_SEARCH_TYPE0`)
  - 1 — **Конвертировать (`VOB_SEARCH_TYPE1`)** — сейчас заблокировано:
    ```csharp
    if (cb.SelectedIndex == 1)
    {
        MessageBox.Show("Not working yet!");
        return;
        comboBoxSearchClassReplace.Visible = true;   // мёртвый код
        radioButtonConvertOld.Visible = true;
        radioButtonConvertNew.Visible = true;
    }
    ```
    (`comboBoxSearchType_SelectedIndexChanged`, ~строка 3648)
  - 2 — Заменить на VobTree, 3 — Удалить, 4 — Сменить динамич. коллизию,
    5 — Поиск несоединённых WP, 6 — Переименовать.
- Контролы конвертации уже есть в `ObjectsWin.Designer.cs` (в `groupBoxSearchClasses`):
  - `comboBoxSearchClassReplace` — целевой класс;
  - `radioButtonConvertOld` («Старый») / `radioButtonConvertNew` («Новый») —
    переключают `treeViewSearchClass` между полями исходного класса (`searchProps`)
    и целевого класса (`newProps`).
- `comboBoxSearchClass_SelectedIndexChanged` (~2473): при выборе класса вызывает
  `Extern_GetClassFields(false)` (поля старого класса) и `Extern_GetConvertSubClasses()`
  (заполняет `comboBoxSearchClassReplace` иерархией классов).
  **Баг:** `AddSubClassConvert()` (DllExport, ~2466) только добавляет в Items,
  без `Items.Clear()` — при повторных выборах элементы накапливаются/дублируются.
- `button9_Click` (~2912) — общая кнопка всех режимов:
  - собирает search-entries из `searchProps` (отмеченные поля «Старый»);
  - вызывает `Imports.Extern_SearchVobs(derived, hasChildren, type, fastMask)`;
  - для режима 1 уже есть вывод результата (`VOB_SEARCH_CONVERT`), confirmation
    (`askSure`) — работает для всех индексов кроме 0 и 5.
- `[DllExport] ConvertVobs()` (~3195) — колбэк движка:
  - парсит дамп вобы в `convertProps`;
  - применяет отмеченные `newProps` (совпадение имён) как значения-оверрайды;
  - **Баги:**
    1. строит итоговый буфер из `words` (исходный массив), а не из `raw`
       (модифицированный) → оверрайды никогда не применяются;
    2. пушит и вызывает `Extern_AddConvertVob()` только если `changed == true`;
    3. локальная переменная `className` (целевой класс) вычислена и не используется —
       след прежнего намерения делать конвертацию класса.
- `Imports.cs`: `Extern_AddConvertVob`, `Extern_GetConvertSubClasses`,
  `Extern_GetClassFields` уже объявлены.

### Движок (`SpacerNET_Union\Search.cpp`)

- `zCVob* currentConvertVob` (строка 192) — текущая вобы для конвертации.
- `SearchFillVobClass(CString vobClass, bool isNewType)` (47):
  - `isNewType=false` → `search.cur_vob` (шаблон исходного класса, по нему идёт поиск);
  - `isNewType=true` → `search.cur_vob_convert` (шаблон целевого класса).
- `SearchGetSubClasses` (129) — заполняет список целевых классов
  (up-classing → сам класс → down-classing) через колбэк `AddSubClassConvert`.
- `SearchHandleConvert(zCVob*& vob)` (502): дамп вобы → Stack_PushString →
  `currentConvertVob = vob` → вызывает UI-колбэк `ConvertVobs()` через
  `GetProcAddress(theApp.module, "ConvertVobs")`.
- `SearchDoConvert(CString prop)` (488): читает дамп обратно **в ту же вобу**
  (`arch->ReadObject(currentConvertVob)`) — класс не меняется, это не конвертация.
- Ветка `if (searchType == SearchVobType::Convert)` в
  `SearchFillVobClass(bool derived, ...)` (898): по каждой найденной вобе
  вызывает `SearchHandleConvert`, считает `resultCount`.
- `Export.cpp`: `Extern_AddConvertVob()` (880) → `SearchDoConvert(Stack_PeekString())`;
  `Extern_GetConvertSubClasses()` (873); `Extern_GetClassFields(bool isNew)` (837).
- `Enums.h`: `SearchVobType { Search=0, Convert, ReplaceVobTree, Remove, DynColl,
  SearchSingleWP, Rename }`.

## Почему не работает (итоги прошлого опыта)

1. UI-блок `MessageBox.Show("Not working yet!"); return;` — режим не включается.
2. Движок читал изменённый дамп в **ту же** вобу — класс никогда не менялся.
3. UI-колбэк строил итоговую строку из `words` вместо `raw` — оверрайды терялись.
4. UI пушил дамп только при `changed` — без оверрайдов конвертация не вызывалась.
5. `comboBoxSearchClassReplace` накапливал дубликаты классов (нет Clear).

## Эталон: оригинальный Spacer Г2

### `Spacer\_bert\spcCVobLogicalDialog.cpp` — режим LOG_TYPE_CONVERT

Общий цикл (~774): для каждой найденной вобы:
```cpp
if (ctrl_action_type.GetCurSel() != LOG_TYPE_CONVERT)
    if (HandleVob(result[i])) count++;
else if (new_classname.IsEmpty() || new_classname == result[i]->GetClassName_())
    if (HandleVob(result[i])) count++;     // тот же класс => только свойства
else
    if (HandleVobExt(result[i])) count++;  // другой класс => конвертация
```

`HandleVob` (815) — поиск+свойства: дамп вобы (ASCII_PROPS, `SetStringEOL("\n")`),
парсинг в `mpropList` (`spcCObjPropertyElement`), сверка с отмеченными `propList`
(старый класс) по имени; при совпадении — действие (REPLACE/CORRECT/COLLECT/CONVERT).

`HandleVobExt` (995) — **конвертация класса**:
1. Дамп старой вобы → `mpropList` (парсинг до первого строка с `[` — заголовок чанка;
   `startPos` — после заголовка).
2. Тот же фильтр по отмеченным полям `propList`.
3. `new_classname` = целевой класс (из `ctrl_classselector_nc`, `PickClassname`
   убирает префикс-точки); если пуст — имя самого вобы.
4. `newvob = (zCVob*)zCObject::CreateNewInstance(new_classname);`
   если NULL — return false (абстрактный класс и т.п.).
5. Дамп `newvob` (дефолтные значения целевого класса) → `npropList`.
6. Перенос значений старый→новый по совпадению имён:
   ```cpp
   for (i = startPos; i < mpropList.GetNumInList(); i++)
       if (тип mpropList[i] не PETclass/PETgroup/PETchunkend)
           // найти в npropList запись с тем же именем
           if (found) npropList[pc] = mpropList[i];
   ```
   (первое совпадение; порядок дампа: Internals, Vob, затем подчанки —
   т.е. верхнеуровневые свойства приоритетнее).
7. Оверрайды из UI: отмеченные `propListNew` (поля нового класса) заменяют значения
   в `npropList` тем же способом.
8. Сборка буфера из `npropList` (каждая запись + "\n"; после строки "END" —
   лишний "\n" — маркер конца чанка).
9. ```cpp
   zCBuffer zbuf(zstrBuf.ToChar(), zstrBuf.Length());
   zCArchiver* arch = zarcFactory.CreateArchiverRead(&zbuf);
   arch->SetStringEOL(zSTRING("\n"));
   arch->ReadObject(newvob);
   ```
10. Замена в мире:
    ```cpp
    void spcCVobLogicalDialog::SwapObject(zCVob* vob, zCVob* newVob)
    {
        zCTree<zCVob>* oldNode   = vob->globalVobTreeNode;
        zCTree<zCVob>* parentNode = oldNode->GetParent();
        zCWorld* wld = vob->GetHomeWorld();
        if (!wld) return;

        wld->AddVobAsChild(newVob, parentNode);

        zCTree<zCVob>* iNode = oldNode->GetFirstChild();
        while (iNode)
        {
            wld->MoveVobSubtreeTo(iNode->GetData(), newVob);
            iNode = iNode->GetNextChild();
        }
        wld->RemoveVob(vob);
    }
    ```
    Затем `vob = 0; zRELEASE(newvob);` (наш ref создания; мир держит свой).
    **Латентный баг оригинала:** если `parentNode == NULL` (воба уровня корня),
    `AddVobAsChild` вернёт 0 — новая воба не попадёт в мир. У себя обрабатываем:
    `parentNode ? AddVobAsChild(newVob, parentNode) : wld->AddVob(newVob)`.

### `Gothic\_ulf\oMobConvert.cpp` — конвертация мобов (для справки)

- `ExchangeVobs(node, newvob)`: Отсоединить детей (`RemoveVobSubtree(child)`,
  сохранить), снять trafo/коллизии, `RemoveVob(old)`, `AddVobAsChild(new, father)`,
  вернуть trafo/коллизии, вернуть детей, `delete(old)`.
- `ConvertMobTo(old, targetClass)`: `CreateNewInstance` + явное копирование
  полей (name, hitp, moveable, takeable, sndMat, visualDestroyed, owner,
  isDestroyed, collDet) + конвертация имени визуала (.3DS→.MDS).
- Вывод: для универсальной конвертации лучше перенос по именам свойств через
  дамп (как HandleVobExt), а не ручное копирование полей.

## Формат дампа `zARC_MODE_ASCII_PROPS` (`ZenGin\_dieter\zArchiverGeneric.cpp`)

- Заголовок объекта: `[% ИмяКласса:Базы... версия индекс]` (WriteChunkStart, 587;
  пустой chunkName → `%`).
- Свойство: `<отступ>имя=тип:значение` (WriteASCIILine, 480; sep0 `=`, sep1 `:`).
  Типы: `int`, `bool`, `float`, `string`, `vec3`, `color`, `raw`, `rawFloat`,
  `enum;ВЫБОРЫ`.
- Группы: `имя=groupBegin:` / `имя=groupEnd:` (только в ASCII_PROPS).
- Конец чанка: `[]`.
- Ссылки на объекты: маркер с индексом в objectList (в дампе — строка с `[`).
- Чтение (`ReadEntryASCII`) — сопоставление **по имени записи**; бинарный режим
  строг к несоответствию класса, ASCII — только warning и continued reading
  (`ReadObject`, 1141: class mismatch → warning, не skip, в не-binary режиме).
- `zCVob::ArchiveVerbose` (zVob.cpp 661) пишет: `pack=0`, `presetName`, `bbox3DWS`,
  `trafoOSToWSRot` (raw), `trafoOSToWSPos` (vec3), группу Vob: `vobName`, `visual`
  (имя), `showVisual`, `visualCamAlign`, `visualAniMode`, `visualAniModeStrength`,
  `vobFarClipZScale`, `cdStatic`, `cdDyn`, `staticVob`, `dynShadow`, `zbias`,
  `isAmbient`; затем подчанки `visual` (полный объект) и `ai`.
  → trafo и visual восстанавливаются из дампа по именам
  (`UnarchiveVerbose`, 883: `SetVisual(visName)`, trafo из `trafoOSToWSRot/Pos`).

## Инфраструктура SpacerNET (важное для реализации)

- **Стек** (`Interchange.cpp`): `Stack_PushString` кладёт; `Stack_PeekString()`
  **читает и удаляет (pop)** значение. UI-колбэки используют Peek (забор значения).
- Колбэки UI ищутся через `GetProcAddress(theApp.module, "ИмяExport")`;
  typedef'ы в `Macros.h`: `compareVobs` (bool()), `callVoidFunc`,
  `updateParentVobRemoveNode (uint)`, `updateParentAddNode (uint, uint)`,
  `addNewVob (uint, uint, int, int)`, `onVobRemove (uint)`.
- Учёт вобы:
  - Создание: `SpacerApp::OnCreateVob(vob, select)` (CreateVobs.cpp 621):
    `CALL_OnCreateVob`, Stack(class, name) → UI `OnVobInsert`,
    `restorator.AddNewVobPos`, `addNode(vob, vob->GetParent(), ...)`.
  - Удаление: `SpacerApp::RemoveVob(vob, useSelect)` (859): проверки
    (LevelCompo с детьми, камера), `itemsLocator.RemoveByItem`,
    `restorator.RemoveByVob`, `OnRemoveVob` (→ UI `OnVobRemove`), waynet,
    `ogame->GetWorld()->RemoveVobSubtree(pVob)` (снимает ПОЛДОДЕРЕВО!),
    `zRELEASE`.
  - Смена родителя: `HandleParentChange(vob, newParent, selectVob)`
    (VobManipulator.cpp 960): `MoveVobSubtreeTo` + UI `UpdateParentRemoveNode`
    + `GetChildrenUpdateParent(node)` (рекурсивно `updateParentAddNode`).
- UI-дерево (`ObjTree.cs`):
  - `OnVobInsert(vob, parent, isNodeBlocked, isSelect)` (1246): `parent == 0` —
    воба уровня корня (под папкой класса); иначе ищет entry родителя.
  - `OnVobRemove(vob)` (1152): `RemoveChildNodesRecursive` — **删 детей из UI**;
    поэтому детей нельзя оставлять под удаляемой вобой.
  - `UpdateParentRemoveNode(ptr)` (729) — отцепить узел от родителя.
  - `updateParentAddNode(ptr, ptrParent)` (677) — прикрепить под нового родителя
    (если parent entry найден; для ptrParent==0 ничего не делает).
- Рефкоунты: `CreateNewInstance`/`new` → ref 1; `AddVobAsChild`/`AddVob` →
  `zADDREF_ACCT` (+1); после вставки в мир свой ref освобождать (`zRELEASE`).
  `RemoveVob` делает AddRef/Release сам.
- `zCWorld` (ZenGin `_dieter\zWorld.cpp`): `AddVobAsChild(child, parentNode)`
  (1833, parentNode==NULL → return 0), `AddVob(vob)` (1932, в корень),
  `RemoveVob(vob)` (1956, только вобу), `RemoveVobSubtree(vob)` (2024, поддерево),
  `MoveVobSubtreeTo(vob, destNode/destVob)` (2055/2068).

## План реализации (ВЫПОЛНЕН 2026-12-15; см. «Сборка и запуск» выше)

### Движок (`SpacerNET_Union`)

1. `Search.cpp`:
   - глобальная `zCVob* currentConvertNewVob = NULL;`
   - хелперы: разбить дамп на строки (std::string), распарсить
     `имя=тип:значение` (пропускать `[...]`, `[]`, groupBegin/groupEnd;
     имя без отступа).
   - `SearchDoConvert(CString prop)` — новая логика (по образцу HandleVobExt):
     - нет `search.cur_vob_convert` (целевой класс не выбран) → выход;
     - `targetClass = search.cur_vob_convert->GetClassDef()`;
       если NULL/abstract → выход;
     - `newVob = zCObject::CreateNewInstance(targetClass->GetClassName_())`;
     - дамп `newVob` → `newLines` (структура целевого класса);
     - карта name→value из `prop` (дамп старой вобы с оверрайдами от UI),
       **первое вхождение** приоритетнее;
     - для каждой property-строки `newLines`: при совпадении имени заменить
       значение на старое (сохранив отступ/имя/тип);
     - собрать буфер, `ReadObject(newVob)`;
     - `currentConvertNewVob = newVob;` (ref 1).
   - `SearchHandleConvert(zCVob*& vob)`:
     - как сейчас: дамп → Stack_PushString → `currentConvertVob = vob` →
       `convert()` (UI применит оверрайды, всегда запушит итоговый дамп и
       вызовет `Extern_AddConvertVob`);
     - если `currentConvertNewVob` → `ExchangeConvertVobs(vob, currentConvertNewVob)`
       + `zRELEASE(currentConvertNewVob)`; result = true;
     - `currentConvertVob = NULL`.
   - новая `SpacerApp::ExchangeConvertVobs(zCVob* vob, zCVob* newVob)`:
     ```cpp
     zCWorld* wld = vob->GetHomeWorld();
     zCTree<zCVob>* parentNode = vob->globalVobTreeNode->GetParent();
     theApp.SetChangesWereMade(true);
     if (parentNode) wld->AddVobAsChild(newVob, parentNode);
     else            wld->AddVob(newVob);
     if (!newVob->globalVobTreeNode) return;           // не вставилось
     theApp.OnCreateVob(newVob, false);                // UI+restorator+события
     // дети: перенести + UI-синхронизация
     iNode = vob->globalVobTreeNode->GetFirstChild();
     while (iNode) {
         next = iNode->GetNextChild(); child = iNode->GetData();
         wld->MoveVobSubtreeTo(child, newVob);
         UpdateParentRemoveNode(child);
         GetChildrenUpdateParent(child->globalVobTreeNode);
         iNode = next;
     }
     RemoveVob(vob, false);                            // теперь без детей
     ```
   - ветка Convert в `SearchFillVobClass`: перед циклом `theApp.SetSelectedVob(NULL)`
     (как в Remove); пропускать зоны (`dynamic_cast<zCZone*>`) и камеру.
2. `SpacerApp.h`: объявить `void ExchangeConvertVobs(zCVob* vob, zCVob* newVob);`
   рядом с `SearchDoConvert` (строка ~506).
3. `Externals.h`: `extern void GetChildrenUpdateParent(zCTree<zCVob>* node);`
   (определён в VobManipulator.cpp 876).
4. `Export.cpp` без изменений (`Extern_AddConvertVob` уже вызывает `SearchDoConvert`).

### UI (`SpacerNET_Interface`)

1. `comboBoxSearchType_SelectedIndexChanged`, case 1: убрать
   `MessageBox("Not working yet!") + return`; показать
   `comboBoxSearchClassReplace`, `radioButtonConvertOld/New`.
2. `comboBoxSearchClass_SelectedIndexChanged`: перед
   `Imports.Extern_GetConvertSubClasses()` сделать
   `comboBoxSearchClassReplace.Items.Clear();`.
3. `button9_Click`: для индекса 1 Require — если
   `comboBoxSearchClassReplace.Text.Trim()` пуст → сообщение
   (новый ключ локализации, например `NO_CONVERT_TARGET_CLASS`) и return.
4. `ConvertVobs()`:
   - строить итоговую строку из `raw` (исправленный баг `words`);
   - пушить всегда (не только при `changed`) + `Extern_AddConvertVob()`;
   - возвращать true.

## Граничные случаи / риски

- Абстрактный целевой класс: `CreateNewInstance` → NULL; UI помечает
  «[abstract class]» — фильтр в движке + проверка в UI.
- Воба без `globalVobTreeNode` / корневой уровень (`parentNode == NULL`) —
  `AddVob` в корень; UI `OnVobInsert` поддерживает `parent == 0`.
- Дети удаляемой вобы: обязательно перенести ДО `RemoveVob` (иначе
  `RemoveVobSubtree` снимет поддерево, а UI `OnVobRemove` удалит детей из дерева).
- Камера/LevelCompo/зоны — не конвертировать (фильтры уже есть в подборе
  результатов; добавить проверки в ветку Convert).
- `SearchGetSubClasses` использует `zCVob::classDef` как границу — не трогать.
- G1/G2: используемые API (`CreateNewInstance`, архиватор, `AddVobAsChild`,
  `MoveVobSubtreeTo`, `RemoveVobSubtree`) — общий Zeuxis; `#if ENGINE` не нужен.
- Оверрайды из «Новых» полей применяются в UI до переноса (движок берёт
  уже модифицированный дамп как источник значений) — порядок совпадает
  с оригиналом (перенос → оверрайды поверх).
- Семантика отметок в «Новый» (код `ConvertVobs`): отметка = **значение из дерева
  «Новый»**. Имя есть в дампе старой вобы → оверрайд: значение заменяется (не менял
  значение — подставится дефолт целевого класса; изменил — твоё). Имени нет в старой
  вобе → поле **добавляется строкой** `name=type:value` в итоговый дамп; движок
  (`BuildArchiveValueMap` + слияние по именам в `SearchDoConvert`) применит его к
  структуре целевого класса — напр. `focusName` есть у oCMOB, но нет у zCVob:
  отметил + ввёл SOPA → у новых мобов проставится SOPA. В логе: `added=N`.
  Без отметок — автоматический перенос по совпадению имён.
- Дублирование имён свойств в разных группах дампа: карта строится по
  первому вхождению (верхнеуровневые свойства дампятся раньше подчанков).

## Проверка (после реализации)

1. Собрать `SpacerNET_Union` (все конфигурации ENGINE, если возможно).
2. Собрать `SpacerNET_Interface`.
3. В игре: загрузить мир, Search → «Конвертировать»: выбрать исходный класс,
   выбрать целевой класс, отметить поля фильтра, кнопка «Конвертировать» →
   вобы заменены, дерево/позиции/дети сохранены, счётчик в логе.
4. Регресс: режимы 0, 2, 3, 4, 5, 6 работают как раньше.
