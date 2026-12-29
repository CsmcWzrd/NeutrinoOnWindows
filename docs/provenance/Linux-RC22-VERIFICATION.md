# RC22

Bounded ScrollWindow::add absolute-to-content child-coordinate conversion with a2401-case boundary matrix. This does not qualify huge viewports, extreme-parent painting, invalid scales or all widget arithmetic. Strict leak/race/long-duration and other-host gates remain open; detect_leaks=0 is not a leak pass.
