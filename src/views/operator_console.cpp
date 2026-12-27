#include "operator_console.hpp"

#include <string>

#include <SDL3/SDL.h>

#include "../components/box.hpp"
#include "../components/dro_button.hpp"
#include "../components/text_button.hpp"

OperatorConsole::OperatorConsole(const Context& ctx)
    : Component(ctx) {
  this->emplace_child<Box>().set_width_percent(100).set_height(50);

  Component& dro = this->emplace_child<Component>()
                       .set_flex_direction(YGFlexDirection::YGFlexDirectionRow)
                       .set_gap(YGGutter::YGGutterColumn, 5)
                       .set_width_percent(100)
                       .set_height(75);

  dro.emplace_child<DroButton>("X").axis_label().set_color(this->ctx_.theme.general.x_axis);
  dro.emplace_child<DroButton>("Y").axis_label().set_color(this->ctx_.theme.general.y_axis);
  dro.emplace_child<DroButton>("Z").axis_label().set_color(this->ctx_.theme.general.z_axis);
  dro.emplace_child<DroButton>("A").axis_label().set_color(this->ctx_.theme.general.a_axis);
  dro.emplace_child<DroButton>("F");
  dro.emplace_child<DroButton>("S");
  dro.emplace_child<DroButton>("T");
  dro.emplace_child<DroButton>("L");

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
  jog_xy.emplace_child<TextButton>("Y-");
  jog_xy.emplace_child<Component>();
  jog_xy.emplace_child<TextButton>("X-");
  jog_xy.emplace_child<TextButton>("{}");
  jog_xy.emplace_child<TextButton>("X+");
  jog_xy.emplace_child<Component>();
  jog_xy.emplace_child<TextButton>("Y+");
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

  TTF_Font* font = this->ctx_.theme.font.small.medium.get();

  macros.emplace_child<TextButton>("Home").label().set_font(font);
  macros.emplace_child<TextButton>("Z Probe").label().set_font(font);
  macros.emplace_child<TextButton>("Clearance").label().set_font(font);
  macros.emplace_child<TextButton>("XYZ Probe").label().set_font(font);
  macros.emplace_child<TextButton>("Work Origin").label().set_font(font);
  macros.emplace_child<TextButton>("Auto Level").label().set_font(font);
  macros.emplace_child<TextButton>("Anchor A").label().set_font(font);
  macros.emplace_child<TextButton>("Anchor B").label().set_font(font);
  macros.emplace_child<TextButton>("Set Origin").label().set_font(font);

  Component& jog_za = panels.emplace_child<Box>().set_grid_column_start_span(2);
}

void OperatorConsole::update(Frame& frame) { Component::update(frame); }

void OperatorConsole::render() { Component::render(); }
