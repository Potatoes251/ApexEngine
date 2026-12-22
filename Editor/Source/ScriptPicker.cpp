#include "ScriptPicker.h"
#include "AssetPicker.h"
#include "EditorIcon.h"

#include "Command/SetScriptPathCommand.h"
#include "CommandManager.h"

#include <filesystem>

using namespace Apex::Resources;
using namespace Apex::Rendering;
using namespace Apex::UserInterface;

void ScriptPicker::Open(Apex::Scripting::ScriptComponent* target)
{
    m_target = target;
    m_isOpen = true;
}

static std::optional<std::string> DrawScriptGrid(IGUI* gui, int cols)
{
    uint32_t scriptIcon = Apex::Editor::EditorIcon::Get("ApexAssets/Icons/script.png");

    gui->BeginChildPanel("##sp_grid", 0.f, -30.f, false);

    gui->PushID("##none");
    bool clearPicked = DrawPickerCell(gui, "None", 0);
    gui->PopID();

    if (clearPicked)
    {
        gui->EndChildPanel();
        return std::string{}; // empty path means "clear"
    }

    int col = 1;
    try
    {
        for (auto& entry : std::filesystem::recursive_directory_iterator("Assets/"))
        {
            if (!entry.is_regular_file()) continue;
            if (entry.path().extension() != ".lua") continue;

            std::string path = entry.path().generic_string();

            if (col > 0 && col % cols != 0)
                gui->SameLine(0.f, Apex::Resources::PICKER_SPACING);

            gui->PushID(path.c_str());
            bool picked = DrawPickerCell(gui, path, scriptIcon);
            gui->PopID();

            if (picked)
            {
                gui->EndChildPanel();
                return path;
            }
            col++;
        }
    }
    catch (std::exception& e)
    {
        gui->Text(std::string("Error: ") + e.what());
    }

    gui->EndChildPanel();
    return std::nullopt;
}

static void CommitScriptSelection(
    Apex::Scripting::ScriptComponent* target,
    const std::string& newPath)
{
    if (target->GetScriptPath() == newPath) return;

    Apex::CtrlZ::CommandManager::Get().Execute(
        std::make_unique<Apex::CtrlZ::SetScriptPathCommand>(target, target->GetScriptPath(), newPath));
}

void ScriptPicker::Draw()
{
    if (!m_isOpen) return;

    if (!std::filesystem::exists("Assets/"))
    {
        m_isOpen = false;
        return;
    }

    m_gui->BeginModalBlock("Select Script");
    m_gui->BeginPanel("Select Script", &m_isOpen, false, true);

    int cols = PickerColumnCount(m_gui->GetAvailableSize()[0]);

    std::optional<std::string> picked = DrawScriptGrid(m_gui, cols);
    if (picked && m_target)
    {
        CommitScriptSelection(m_target, *picked);
        m_newScript = true;
        m_isOpen = false;
    }

    m_gui->EndPanel();
    m_gui->EndModalBlock();
}