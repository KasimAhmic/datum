#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <yoga/Yoga.h>

#include "../context.hpp"

struct Frame {
  double delta;
  SDL_Cursor* cursor;
};

class Component {
public:
  explicit Component(const Context& ctx);
  virtual ~Component();

  Component(const Component&)            = delete;
  Component& operator=(const Component&) = delete;

  virtual void update(Frame& frame);
  virtual void render();
  virtual void handle_event(const SDL_Event& event);
  virtual void on_pixel_density_changed();

  Component& add_child(std::unique_ptr<Component> child);

  /**
   * TODO: Queue additions after component is done rendering
   */
  template <std::derived_from<Component> T, typename... Args>
  T& emplace_child(Args&&... args) {
    auto child     = std::make_unique<T>(this->ctx_, std::forward<Args>(args)...);
    child->parent_ = this;
    T& ref         = *child;
    this->add_child(std::move(child));
    return ref;
  }

  [[nodiscard]] SDL_FRect logical_bounds() const;
  [[nodiscard]] SDL_FRect physical_bounds() const;

  [[nodiscard]] YGNodeRef node();

  Component& set_direction(YGDirection value);
  [[nodiscard]] YGDirection direction();

  Component& set_flex_direction(YGFlexDirection flex_direction);
  [[nodiscard]] YGFlexDirection flex_direction();

  Component& set_justify_content(YGJustify justify_content);
  [[nodiscard]] YGJustify justify_content();

  Component& set_justify_items(YGJustify justify_items);
  [[nodiscard]] YGJustify justify_items();

  Component& set_justify_self(YGJustify justify_self);
  [[nodiscard]] YGJustify justify_self();

  Component& set_align_content(YGAlign align_content);
  [[nodiscard]] YGAlign align_content();

  Component& set_align_items(YGAlign align_items);
  [[nodiscard]] YGAlign align_items();

  Component& set_align_self(YGAlign align_self);
  [[nodiscard]] YGAlign align_self();

  Component& set_position_type(YGPositionType position_type);
  [[nodiscard]] YGPositionType position_type();

  Component& set_flex_wrap(YGWrap flex_wrap);
  [[nodiscard]] YGWrap flex_wrap();

  Component& set_overflow(YGOverflow overflow);
  [[nodiscard]] YGOverflow overflow();

  Component& set_display(YGDisplay display);
  [[nodiscard]] YGDisplay display();

  Component& set_flex(float flex);
  [[nodiscard]] float flex();

  Component& set_flex_grow(float flex_grow);
  [[nodiscard]] float flex_grow();

  Component& set_flex_shrink(float flex_shrink);
  [[nodiscard]] float flex_shrink();

  Component& set_order(int order);
  [[nodiscard]] int order();

  Component& set_flex_basis(float flex_basis);
  Component& set_flex_basis_percent(float flex_basis_percent);
  Component& set_flex_basis_auto();
  Component& set_flex_basis_max_content();
  Component& set_flex_basis_fit_content();
  Component& set_flex_basis_stretch();
  [[nodiscard]] YGValue flex_basis();

  Component& set_position(YGEdge edge, float points);
  Component& set_position_percent(YGEdge edge, float percent);
  Component& set_position_auto(YGEdge edge);
  [[nodiscard]] YGValue position(YGEdge edge);

  Component& set_margin(YGEdge edge, float points);
  Component& set_margin_percent(YGEdge edge, float percent);
  Component& set_margin_auto(YGEdge edge);
  [[nodiscard]] YGValue margin(YGEdge edge);

  Component& set_padding(YGEdge edge, float points);
  Component& set_padding_percent(YGEdge edge, float percent);
  [[nodiscard]] YGValue padding(YGEdge edge);

  Component& set_border(YGEdge edge, float border);
  [[nodiscard]] float border(YGEdge edge);

  Component& set_gap(YGGutter gutter, float gap_length);
  Component& set_gap_percent(YGGutter gutter, float percent);
  [[nodiscard]] YGValue gap(YGGutter gutter);

  Component& set_box_sizing(YGBoxSizing box_sizing);
  [[nodiscard]] YGBoxSizing box_sizing();

  Component& set_width(float points);
  Component& set_width_percent(float percent);
  Component& set_width_auto();
  Component& set_width_max_content();
  Component& set_width_fit_content();
  Component& set_width_stretch();
  [[nodiscard]] YGValue width();

  Component& set_height(float points);
  Component& set_height_percent(float percent);
  Component& set_height_auto();
  Component& set_height_max_content();
  Component& set_height_fit_content();
  Component& set_height_stretch();
  [[nodiscard]] YGValue height();

  Component& set_min_width(float min_width);
  Component& set_min_width_percent(float min_width);
  Component& set_min_width_max_content();
  Component& set_min_width_fit_content();
  Component& set_min_width_stretch();
  [[nodiscard]] YGValue min_width();

  Component& set_min_height(float min_height);
  Component& set_min_height_percent(float min_height);
  Component& set_min_height_max_content();
  Component& set_min_height_fit_content();
  Component& set_min_height_stretch();
  [[nodiscard]] YGValue min_height();

  Component& set_max_width(float max_width);
  Component& set_max_width_percent(float max_width);
  Component& set_max_width_max_content();
  Component& set_max_width_fit_content();
  Component& set_max_width_stretch();
  [[nodiscard]] YGValue max_width();

  Component& set_max_height(float max_height);
  Component& set_max_height_percent(float max_height);
  Component& set_max_height_max_content();
  Component& set_max_height_fit_content();
  Component& set_max_height_stretch();
  [[nodiscard]] YGValue max_height();

  Component& set_aspect_ratio(float aspect_ratio);
  [[nodiscard]] float aspect_ratio();

  Component& set_grid_column_start(std::int32_t grid_column_start);
  Component& set_grid_column_start_auto();
  Component& set_grid_column_start_span(std::int32_t span);
  [[nodiscard]] std::int32_t grid_column_start();

  Component& set_grid_column_end(std::int32_t grid_column_end);
  Component& set_grid_column_end_auto();
  Component& set_grid_column_end_span(std::int32_t span);
  [[nodiscard]] std::int32_t grid_column_end();

  Component& set_grid_row_start(std::int32_t grid_row_start);
  Component& set_grid_row_start_auto();
  Component& set_grid_row_start_span(std::int32_t span);
  [[nodiscard]] std::int32_t grid_row_start();

  Component& set_grid_row_end(std::int32_t grid_row_end);
  Component& set_grid_row_end_auto();
  Component& set_grid_row_end_span(std::int32_t span);
  [[nodiscard]] std::int32_t grid_row_end();

  Component& set_grid_template_columns_count(size_t count);
  Component& set_grid_template_column(size_t index, YGGridTrackType type, float value);
  Component& set_grid_template_column_min_max(size_t index,
                                              YGGridTrackType min_type,
                                              float min_value,
                                              YGGridTrackType max_type,
                                              float max_value);
  Component& set_grid_template_columns_auto_repeat(YGGridAutoRepeat auto_repeat,
                                                   size_t start_index,
                                                   size_t track_count);

  Component& set_grid_template_rows_count(size_t count);
  Component& set_grid_template_row(size_t index, YGGridTrackType type, float value);
  Component& set_grid_template_row_min_max(size_t index,
                                           YGGridTrackType min_type,
                                           float min_value,
                                           YGGridTrackType max_type,
                                           float max_value);
  Component& set_grid_template_rows_auto_repeat(YGGridAutoRepeat auto_repeat, size_t start_index, size_t track_count);

  Component& set_grid_auto_columns_count(size_t count);
  Component& set_grid_auto_column(size_t index, YGGridTrackType type, float value);
  Component& set_grid_auto_column_min_max(size_t index,
                                          YGGridTrackType min_type,
                                          float min_value,
                                          YGGridTrackType max_type,
                                          float max_value);
  Component& set_grid_auto_rows_count(size_t count);

  Component& set_grid_auto_row(size_t index, YGGridTrackType type, float value);
  Component& set_grid_auto_row_min_max(size_t index,
                                       YGGridTrackType min_type,
                                       float min_value,
                                       YGGridTrackType max_type,
                                       float max_value);
  Component& set_grid_auto_flow(YGGridAutoFlow grid_auto_flow);

  Component& set_grid_template_areas_count(size_t row_count, size_t column_count, size_t area_count);
  Component& set_grid_template_area(size_t index,
                                    const char* name,
                                    int row_start,
                                    int row_end,
                                    int column_start,
                                    int column_end);

  Component& set_grid_area(const char* name);

protected:
  const Context& ctx_;
  const Component* parent_;

  void draw_outline(const SDL_FRect& rect, SDL_Color color) const;

private:
  YGNodeRef node_;
  std::vector<std::unique_ptr<Component>> children_;
};
