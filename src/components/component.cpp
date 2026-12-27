#include "component.hpp"

#include <cstdint>
#include <memory>
#include <utility>

#include <yoga/YGNode.h>

Component::Component(const Context& ctx)
    : ctx_{ctx},
      parent_{},
      node_{YGNodeNew()},
      children_{} {}

Component::~Component() { YGNodeFree(this->node_); }

void Component::update(Frame& frame) {
  for (auto& child : this->children_) {
    child->update(frame);
  }
}

void Component::render() {
  for (auto& child : this->children_) {
    child->render();
  }
}

void Component::handle_event(const SDL_Event& event) {
  for (auto& child : this->children_) {
    child->handle_event(event);
  }
}

void Component::on_pixel_density_changed() {
  for (auto& child : this->children_) {
    child->on_pixel_density_changed();
  }
}

Component& Component::add_child(std::unique_ptr<Component> child) {
  child->parent_ = this;
  YGNodeInsertChild(this->node_, child->node(), YGNodeGetChildCount(this->node_));
  this->children_.push_back(std::move(child));
  return *this;
}

SDL_FRect Component::logical_bounds() const {
  float x = 0;
  float y = 0;

  for (YGNodeRef n = this->node_; n != nullptr; n = YGNodeGetParent(n)) {
    x += YGNodeLayoutGetLeft(n);
    y += YGNodeLayoutGetTop(n);
  }

  return {
      .x = x,
      .y = y,
      .w = YGNodeLayoutGetWidth(this->node_),
      .h = YGNodeLayoutGetHeight(this->node_),
  };
}

SDL_FRect Component::physical_bounds() const {
  const SDL_FRect bounds = this->logical_bounds();
  const float density    = this->ctx_.pixel_density;

  return {
      .x = bounds.x * density,
      .y = bounds.y * density,
      .w = bounds.w * density,
      .h = bounds.h * density,
  };
}

void Component::draw_outline(const SDL_FRect& rect, SDL_Color color) const {
  const float thickness = this->ctx_.pixel_density;

  SDL_SetRenderDrawColor(this->ctx_.renderer, Spread(color));

  if (rect.w <= 2 * thickness || rect.h <= 2 * thickness) {
    SDL_RenderFillRect(this->ctx_.renderer, &rect);
    return;
  }

  const SDL_FRect edges[] = {
      {rect.x, rect.y, rect.w, thickness},
      {rect.x, rect.y + rect.h - thickness, rect.w, thickness},
      {rect.x, rect.y + thickness, thickness, rect.h - 2 * thickness},
      {rect.x + rect.w - thickness, rect.y + thickness, thickness, rect.h - 2 * thickness},
  };

  SDL_RenderFillRects(this->ctx_.renderer, edges, SDL_arraysize(edges));
}

YGNodeRef Component::node() { return this->node_; }

Component& Component::set_direction(const YGDirection value) {
  YGNodeStyleSetDirection(this->node_, value);
  return *this;
}

YGDirection Component::direction() { return YGNodeStyleGetDirection(this->node_); }

Component& Component::set_flex_direction(const YGFlexDirection flex_direction) {
  YGNodeStyleSetFlexDirection(this->node_, flex_direction);
  return *this;
}

YGFlexDirection Component::flex_direction() { return YGNodeStyleGetFlexDirection(this->node_); }

Component& Component::set_justify_content(const YGJustify justify_content) {
  YGNodeStyleSetJustifyContent(this->node_, justify_content);
  return *this;
}

YGJustify Component::justify_content() { return YGNodeStyleGetJustifyContent(this->node_); }

Component& Component::set_justify_items(const YGJustify justify_items) {
  YGNodeStyleSetJustifyItems(this->node_, justify_items);
  return *this;
}

YGJustify Component::justify_items() { return YGNodeStyleGetJustifyItems(this->node_); }

Component& Component::set_justify_self(const YGJustify justify_self) {
  YGNodeStyleSetJustifySelf(this->node_, justify_self);
  return *this;
}

YGJustify Component::justify_self() { return YGNodeStyleGetJustifySelf(this->node_); }

Component& Component::set_align_content(const YGAlign align_content) {
  YGNodeStyleSetAlignContent(this->node_, align_content);
  return *this;
}

YGAlign Component::align_content() { return YGNodeStyleGetAlignContent(this->node_); }

Component& Component::set_align_items(const YGAlign align_items) {
  YGNodeStyleSetAlignItems(this->node_, align_items);
  return *this;
}

YGAlign Component::align_items() { return YGNodeStyleGetAlignItems(this->node_); }

Component& Component::set_align_self(const YGAlign align_self) {
  YGNodeStyleSetAlignSelf(this->node_, align_self);
  return *this;
}

YGAlign Component::align_self() { return YGNodeStyleGetAlignSelf(this->node_); }

Component& Component::set_position_type(const YGPositionType position_type) {
  YGNodeStyleSetPositionType(this->node_, position_type);
  return *this;
}

YGPositionType Component::position_type() { return YGNodeStyleGetPositionType(this->node_); }

Component& Component::set_flex_wrap(const YGWrap flex_wrap) {
  YGNodeStyleSetFlexWrap(this->node_, flex_wrap);
  return *this;
}

YGWrap Component::flex_wrap() { return YGNodeStyleGetFlexWrap(this->node_); }

Component& Component::set_overflow(const YGOverflow overflow) {
  YGNodeStyleSetOverflow(this->node_, overflow);
  return *this;
}

YGOverflow Component::overflow() { return YGNodeStyleGetOverflow(this->node_); }

Component& Component::set_display(const YGDisplay display) {
  YGNodeStyleSetDisplay(this->node_, display);
  return *this;
}

YGDisplay Component::display() { return YGNodeStyleGetDisplay(this->node_); }

Component& Component::set_flex(const float flex) {
  YGNodeStyleSetFlex(this->node_, flex);
  return *this;
}

float Component::flex() { return YGNodeStyleGetFlex(this->node_); }

Component& Component::set_flex_grow(const float flex_grow) {
  YGNodeStyleSetFlexGrow(this->node_, flex_grow);
  return *this;
}

float Component::flex_grow() { return YGNodeStyleGetFlexGrow(this->node_); }

Component& Component::set_flex_shrink(const float flex_shrink) {
  YGNodeStyleSetFlexShrink(this->node_, flex_shrink);
  return *this;
}

float Component::flex_shrink() { return YGNodeStyleGetFlexShrink(this->node_); }

Component& Component::set_order(const int order) {
  YGNodeStyleSetOrder(this->node_, order);
  return *this;
}

int Component::order() { return YGNodeStyleGetOrder(this->node_); }

Component& Component::set_flex_basis(const float flex_basis) {
  YGNodeStyleSetFlexBasis(this->node_, flex_basis);
  return *this;
}

Component& Component::set_flex_basis_percent(const float flex_basis_percent) {
  YGNodeStyleSetFlexBasisPercent(this->node_, flex_basis_percent);
  return *this;
}

Component& Component::set_flex_basis_auto() {
  YGNodeStyleSetFlexBasisAuto(this->node_);
  return *this;
}

Component& Component::set_flex_basis_max_content() {
  YGNodeStyleSetFlexBasisMaxContent(this->node_);
  return *this;
}

Component& Component::set_flex_basis_fit_content() {
  YGNodeStyleSetFlexBasisFitContent(this->node_);
  return *this;
}

Component& Component::set_flex_basis_stretch() {
  YGNodeStyleSetFlexBasisStretch(this->node_);
  return *this;
}

YGValue Component::flex_basis() { return YGNodeStyleGetFlexBasis(this->node_); }

Component& Component::set_position(YGEdge edge, float points) {
  YGNodeStyleSetPosition(this->node_, edge, points);
  return *this;
}

Component& Component::set_position_percent(YGEdge edge, float percent) {
  YGNodeStyleSetPositionPercent(this->node_, edge, percent);
  return *this;
}

Component& Component::set_position_auto(YGEdge edge) {
  YGNodeStyleSetPositionAuto(this->node_, edge);
  return *this;
}

YGValue Component::position(YGEdge edge) { return YGNodeStyleGetPosition(this->node_, edge); }

Component& Component::set_margin(YGEdge edge, float points) {
  YGNodeStyleSetMargin(this->node_, edge, points);
  return *this;
}

Component& Component::set_margin_percent(YGEdge edge, float percent) {
  YGNodeStyleSetMarginPercent(this->node_, edge, percent);
  return *this;
}

Component& Component::set_margin_auto(YGEdge edge) {
  YGNodeStyleSetMarginAuto(this->node_, edge);
  return *this;
}

YGValue Component::margin(YGEdge edge) { return YGNodeStyleGetMargin(this->node_, edge); }

Component& Component::set_padding(YGEdge edge, float points) {
  YGNodeStyleSetPadding(this->node_, edge, points);
  return *this;
}

Component& Component::set_padding_percent(YGEdge edge, float percent) {
  YGNodeStyleSetPaddingPercent(this->node_, edge, percent);
  return *this;
}

YGValue Component::padding(YGEdge edge) { return YGNodeStyleGetPadding(this->node_, edge); }

Component& Component::set_border(const YGEdge edge, const float border) {
  YGNodeStyleSetBorder(this->node_, edge, border);
  return *this;
}

float Component::border(YGEdge edge) { return YGNodeStyleGetBorder(this->node_, edge); }

Component& Component::set_gap(const YGGutter gutter, const float gap_length) {
  YGNodeStyleSetGap(this->node_, gutter, gap_length);
  return *this;
}

Component& Component::set_gap_percent(YGGutter gutter, float percent) {
  YGNodeStyleSetGapPercent(this->node_, gutter, percent);
  return *this;
}

YGValue Component::gap(YGGutter gutter) { return YGNodeStyleGetGap(this->node_, gutter); }

Component& Component::set_box_sizing(YGBoxSizing box_sizing) {
  YGNodeStyleSetBoxSizing(this->node_, box_sizing);
  return *this;
}

YGBoxSizing Component::box_sizing() { return YGNodeStyleGetBoxSizing(this->node_); }

Component& Component::set_width(float points) {
  YGNodeStyleSetWidth(this->node_, points);
  return *this;
}

Component& Component::set_width_percent(float percent) {
  YGNodeStyleSetWidthPercent(this->node_, percent);
  return *this;
}

Component& Component::set_width_auto() {
  YGNodeStyleSetWidthAuto(this->node_);
  return *this;
}

Component& Component::set_width_max_content() {
  YGNodeStyleSetWidthMaxContent(this->node_);
  return *this;
}

Component& Component::set_width_fit_content() {
  YGNodeStyleSetWidthFitContent(this->node_);
  return *this;
}

Component& Component::set_width_stretch() {
  YGNodeStyleSetWidthStretch(this->node_);
  return *this;
}

YGValue Component::width() { return YGNodeStyleGetWidth(this->node_); }

Component& Component::set_height(float points) {
  YGNodeStyleSetHeight(this->node_, points);
  return *this;
}

Component& Component::set_height_percent(float percent) {
  YGNodeStyleSetHeightPercent(this->node_, percent);
  return *this;
}

Component& Component::set_height_auto() {
  YGNodeStyleSetHeightAuto(this->node_);
  return *this;
}

Component& Component::set_height_max_content() {
  YGNodeStyleSetHeightMaxContent(this->node_);
  return *this;
}

Component& Component::set_height_fit_content() {
  YGNodeStyleSetHeightFitContent(this->node_);
  return *this;
}

Component& Component::set_height_stretch() {
  YGNodeStyleSetHeightStretch(this->node_);
  return *this;
}

YGValue Component::height() { return YGNodeStyleGetHeight(this->node_); }

Component& Component::set_min_width(const float min_width) {
  YGNodeStyleSetMinWidth(this->node_, min_width);
  return *this;
}

Component& Component::set_min_width_percent(const float min_width) {
  YGNodeStyleSetMinWidthPercent(this->node_, min_width);
  return *this;
}

Component& Component::set_min_width_max_content() {
  YGNodeStyleSetMinWidthMaxContent(this->node_);
  return *this;
}

Component& Component::set_min_width_fit_content() {
  YGNodeStyleSetMinWidthFitContent(this->node_);
  return *this;
}

Component& Component::set_min_width_stretch() {
  YGNodeStyleSetMinWidthStretch(this->node_);
  return *this;
}

YGValue Component::min_width() { return YGNodeStyleGetMinWidth(this->node_); }

Component& Component::set_min_height(const float min_height) {
  YGNodeStyleSetMinHeight(this->node_, min_height);
  return *this;
}

Component& Component::set_min_height_percent(const float min_height) {
  YGNodeStyleSetMinHeightPercent(this->node_, min_height);
  return *this;
}

Component& Component::set_min_height_max_content() {
  YGNodeStyleSetMinHeightMaxContent(this->node_);
  return *this;
}

Component& Component::set_min_height_fit_content() {
  YGNodeStyleSetMinHeightFitContent(this->node_);
  return *this;
}

Component& Component::set_min_height_stretch() {
  YGNodeStyleSetMinHeightStretch(this->node_);
  return *this;
}

YGValue Component::min_height() { return YGNodeStyleGetMinHeight(this->node_); }

Component& Component::set_max_width(const float max_width) {
  YGNodeStyleSetMaxWidth(this->node_, max_width);
  return *this;
}

Component& Component::set_max_width_percent(const float max_width) {
  YGNodeStyleSetMaxWidthPercent(this->node_, max_width);
  return *this;
}

Component& Component::set_max_width_max_content() {
  YGNodeStyleSetMaxWidthMaxContent(this->node_);
  return *this;
}

Component& Component::set_max_width_fit_content() {
  YGNodeStyleSetMaxWidthFitContent(this->node_);
  return *this;
}

Component& Component::set_max_width_stretch() {
  YGNodeStyleSetMaxWidthStretch(this->node_);
  return *this;
}

YGValue Component::max_width() { return YGNodeStyleGetMaxWidth(this->node_); }

Component& Component::set_max_height(const float max_height) {
  YGNodeStyleSetMaxHeight(this->node_, max_height);
  return *this;
}

Component& Component::set_max_height_percent(const float max_height) {
  YGNodeStyleSetMaxHeightPercent(this->node_, max_height);
  return *this;
}

Component& Component::set_max_height_max_content() {
  YGNodeStyleSetMaxHeightMaxContent(this->node_);
  return *this;
}

Component& Component::set_max_height_fit_content() {
  YGNodeStyleSetMaxHeightFitContent(this->node_);
  return *this;
}

Component& Component::set_max_height_stretch() {
  YGNodeStyleSetMaxHeightStretch(this->node_);
  return *this;
}

YGValue Component::max_height() { return YGNodeStyleGetMaxHeight(this->node_); }

Component& Component::set_aspect_ratio(const float aspect_ratio) {
  YGNodeStyleSetAspectRatio(this->node_, aspect_ratio);
  return *this;
}

float Component::aspect_ratio() { return YGNodeStyleGetAspectRatio(this->node_); }

Component& Component::set_grid_column_start(int32_t grid_column_start) {
  YGNodeStyleSetGridColumnStart(this->node_, grid_column_start);
  return *this;
}

Component& Component::set_grid_column_start_auto() {
  YGNodeStyleSetGridColumnStartAuto(this->node_);
  return *this;
}

Component& Component::set_grid_column_start_span(int32_t span) {
  YGNodeStyleSetGridColumnStartSpan(this->node_, span);
  return *this;
}

std::int32_t Component::grid_column_start() { return YGNodeStyleGetGridColumnStart(this->node_); }

Component& Component::set_grid_column_end(int32_t grid_column_end) {
  YGNodeStyleSetGridColumnEnd(this->node_, grid_column_end);
  return *this;
}

Component& Component::set_grid_column_end_auto() {
  YGNodeStyleSetGridColumnEndAuto(this->node_);
  return *this;
}

Component& Component::set_grid_column_end_span(int32_t span) {
  YGNodeStyleSetGridColumnEndSpan(this->node_, span);
  return *this;
}

std::int32_t Component::grid_column_end() { return YGNodeStyleGetGridColumnEnd(this->node_); }

Component& Component::set_grid_row_start(int32_t grid_row_start) {
  YGNodeStyleSetGridRowStart(this->node_, grid_row_start);
  return *this;
}

Component& Component::set_grid_row_start_auto() {
  YGNodeStyleSetGridRowStartAuto(this->node_);
  return *this;
}

Component& Component::set_grid_row_start_span(int32_t span) {
  YGNodeStyleSetGridRowStartSpan(this->node_, span);
  return *this;
}

std::int32_t Component::grid_row_start() { return YGNodeStyleGetGridRowStart(this->node_); }

Component& Component::set_grid_row_end(int32_t grid_row_end) {
  YGNodeStyleSetGridRowEnd(this->node_, grid_row_end);
  return *this;
}

Component& Component::set_grid_row_end_auto() {
  YGNodeStyleSetGridRowEndAuto(this->node_);
  return *this;
}

Component& Component::set_grid_row_end_span(int32_t span) {
  YGNodeStyleSetGridRowEndSpan(this->node_, span);
  return *this;
}

std::int32_t Component::grid_row_end() { return YGNodeStyleGetGridRowEnd(this->node_); }

Component& Component::set_grid_template_columns_count(size_t count) {
  YGNodeStyleSetGridTemplateColumnsCount(this->node_, count);
  return *this;
}

Component& Component::set_grid_template_column(size_t index, YGGridTrackType type, float value) {
  YGNodeStyleSetGridTemplateColumn(this->node_, index, type, value);
  return *this;
}

Component& Component::set_grid_template_column_min_max(size_t index,
                                                       YGGridTrackType min_type,
                                                       float min_value,
                                                       YGGridTrackType max_type,
                                                       float max_value) {
  YGNodeStyleSetGridTemplateColumnMinMax(this->node_, index, min_type, min_value, max_type, max_value);
  return *this;
}

Component& Component::set_grid_template_columns_auto_repeat(YGGridAutoRepeat auto_repeat,
                                                            size_t start_index,
                                                            size_t track_count) {
  YGNodeStyleSetGridTemplateColumnsAutoRepeat(this->node_, auto_repeat, start_index, track_count);
  return *this;
}

Component& Component::set_grid_template_rows_count(size_t count) {
  YGNodeStyleSetGridTemplateRowsCount(this->node_, count);
  return *this;
}

Component& Component::set_grid_template_row(size_t index, YGGridTrackType type, float value) {
  YGNodeStyleSetGridTemplateRow(this->node_, index, type, value);
  return *this;
}

Component& Component::set_grid_template_row_min_max(size_t index,
                                                    YGGridTrackType min_type,
                                                    float min_value,
                                                    YGGridTrackType max_type,
                                                    float max_value) {
  YGNodeStyleSetGridTemplateRowMinMax(this->node_, index, min_type, min_value, max_type, max_value);
  return *this;
}

Component& Component::set_grid_template_rows_auto_repeat(YGGridAutoRepeat auto_repeat,
                                                         size_t start_index,
                                                         size_t track_count) {
  YGNodeStyleSetGridTemplateRowsAutoRepeat(this->node_, auto_repeat, start_index, track_count);
  return *this;
}

Component& Component::set_grid_auto_columns_count(size_t count) {
  YGNodeStyleSetGridAutoColumnsCount(this->node_, count);
  return *this;
}

Component& Component::set_grid_auto_column(size_t index, YGGridTrackType type, float value) {
  YGNodeStyleSetGridAutoColumn(this->node_, index, type, value);
  return *this;
}

Component& Component::set_grid_auto_column_min_max(size_t index,
                                                   YGGridTrackType min_type,
                                                   float min_value,
                                                   YGGridTrackType max_type,
                                                   float max_value) {
  YGNodeStyleSetGridAutoColumnMinMax(this->node_, index, min_type, min_value, max_type, max_value);
  return *this;
}

Component& Component::set_grid_auto_rows_count(size_t count) {
  YGNodeStyleSetGridAutoRowsCount(this->node_, count);
  return *this;
}

Component& Component::set_grid_auto_row(size_t index, YGGridTrackType type, float value) {
  YGNodeStyleSetGridAutoRow(this->node_, index, type, value);
  return *this;
}

Component& Component::set_grid_auto_row_min_max(size_t index,
                                                YGGridTrackType min_type,
                                                float min_value,
                                                YGGridTrackType max_type,
                                                float max_value) {
  YGNodeStyleSetGridAutoRowMinMax(this->node_, index, min_type, min_value, max_type, max_value);
  return *this;
}

Component& Component::set_grid_auto_flow(YGGridAutoFlow grid_auto_flow) {
  YGNodeStyleSetGridAutoFlow(this->node_, grid_auto_flow);
  return *this;
}

Component& Component::set_grid_template_areas_count(size_t row_count, size_t column_count, size_t area_count) {
  YGNodeStyleSetGridTemplateAreasCount(this->node_, row_count, column_count, area_count);
  return *this;
}

Component& Component::set_grid_template_area(size_t index,
                                             const char* name,
                                             int row_start,
                                             int row_end,
                                             int column_start,
                                             int column_end) {
  YGNodeStyleSetGridTemplateArea(this->node_, index, name, row_start, row_end, column_start, column_end);
  return *this;
}

Component& Component::set_grid_area(const char* name) {
  YGNodeStyleSetGridArea(this->node_, name);
  return *this;
}
