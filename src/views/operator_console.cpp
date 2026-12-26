#include "operator_console.hpp"

#include <SDL3/SDL.h>

#include "../components/box.hpp"
#include "../components/button.hpp"
#include "../components/text.hpp"

OperatorConsole::OperatorConsole(const Context& ctx)
    : Component(ctx) {
  this->emplace_child<Box>().set_width_percent(100).set_height(50);

  Component& dro = this->emplace_child<Component>()
                       .set_flex_direction(YGFlexDirection::YGFlexDirectionRow)
                       .set_gap(YGGutter::YGGutterColumn, 5)
                       .set_width_percent(100)
                       .set_height(75);

  for (int i = 0; i < 8; i++) {
    dro.emplace_child<Button>().set_flex(1).set_height_percent(100);
  }

  Component& panels = this->emplace_child<Component>()
                          .set_display(YGDisplay::YGDisplayGrid)
                          .set_grid_template_rows_count(2)
                          .set_grid_template_row(0, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_row(1, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_columns_count(5)
                          .set_grid_template_column(0, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_column(1, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_column(2, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_column(3, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_column(4, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_gap(YGGutter::YGGutterAll, 5)
                          .set_width_percent(100)
                          .set_flex_grow(1);

  Component& files = panels.emplace_child<Box>().set_grid_column_start_span(2);

  Component& gcode = panels.emplace_child<Box>().set_grid_column_start_span(3);

  Component& jog_xy = panels.emplace_child<Box>()
                          .set_grid_column_start_span(2)
                          .set_display(YGDisplay::YGDisplayGrid)
                          .set_grid_template_rows_count(3)
                          .set_grid_template_row(0, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_row(1, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_row(2, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_columns_count(3)
                          .set_grid_template_column(0, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_column(1, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_column(2, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_gap(YGGutter::YGGutterAll, 5)
                          .set_width_percent(100)
                          .set_flex_grow(1)
                          .set_padding(YGEdge::YGEdgeAll, 5);

  jog_xy.emplace_child<Component>();
  jog_xy.emplace_child<Button>().emplace_child<Text>("Y-", this->ctx_.theme.font.dm_mono.regular.get()).set_flex(1);
  jog_xy.emplace_child<Component>();
  jog_xy.emplace_child<Button>();
  jog_xy.emplace_child<Button>();
  jog_xy.emplace_child<Button>();
  jog_xy.emplace_child<Component>();
  jog_xy.emplace_child<Button>();
  jog_xy.emplace_child<Component>();

  Component& macros = panels.emplace_child<Box>()
                          .set_grid_column_start_span(1)
                          .set_display(YGDisplay::YGDisplayGrid)
                          .set_grid_template_rows_count(5)
                          .set_grid_template_row(0, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_row(1, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_row(2, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_row(3, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_row(4, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_columns_count(2)
                          .set_grid_template_column(0, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_grid_template_column(1, YGGridTrackType::YGGridTrackTypeFr, 1)
                          .set_gap(YGGutter::YGGutterAll, 5)
                          .set_width_percent(100)
                          .set_flex_grow(1)
                          .set_padding(YGEdge::YGEdgeAll, 5);

  for (int i = 0; i < 5; ++i)
    for (int j = 0; j < 2; ++j)
      macros.emplace_child<Button>();

  Component& jog_za = panels.emplace_child<Box>().set_grid_column_start_span(2);
}

void OperatorConsole::update(Frame& frame) { Component::update(frame); }

void OperatorConsole::render() { Component::render(); }
