import 'package:material_ui/material_ui.dart';

class RightScrollbarBehavior extends MaterialScrollBehavior {
  const RightScrollbarBehavior();

  @override
  Widget buildScrollbar(
    BuildContext context,
    Widget child,
    ScrollableDetails details,
  ) {
    final isDesktop = switch (getPlatform(context)) {
      TargetPlatform.linux ||
      TargetPlatform.macOS ||
      TargetPlatform.windows => true,
      TargetPlatform.android ||
      TargetPlatform.fuchsia ||
      TargetPlatform.iOS => false,
    };
    if (isDesktop &&
        (details.direction == AxisDirection.down ||
            details.direction == AxisDirection.up)) {
      return Scrollbar(
        controller: details.controller,
        scrollbarOrientation: ScrollbarOrientation.right,
        child: Padding(padding: const EdgeInsets.only(right: 8), child: child),
      );
    }
    return super.buildScrollbar(context, child, details);
  }
}
