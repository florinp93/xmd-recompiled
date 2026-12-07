#pragma once

#include <memory>

#include <rex/input/input_system.h>
#include <rex/input/mnk/mnk_input_driver.h>
#include <rex/rex_app.h>

#include "frame_rate_hooks.h"

class XmdApp : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<XmdApp>(new XmdApp(ctx, "xmd", PPCImageConfig));
  }

  void OnPreSetup(rex::RuntimeConfig& config) override {
    if (config.gpu_plugin.empty() && !config.graphics) {
      config.gpu_plugin = "xenos";
    }
  }

  void OnPostSetup() override {
    if (auto* input_sys = static_cast<rex::input::InputSystem*>(runtime()->input_system())) {
      input_sys->AddDriver(std::make_unique<rex::input::mnk::MnkInputDriver>(window(), 1));
    }
    SetGuestFrameStats(&frame_rate::GuestFrameStats);
  }
};
