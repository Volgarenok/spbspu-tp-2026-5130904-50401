#include <algorithm>
#include <cmath>
#include <functional>
#include <numeric>
#include <cstddef>

#include "geometry.hpp"

namespace kondrat
{
  using namespace std::placeholders;

  struct Segment
  {
    Point first;
    Point second;
  };

  struct Triangle
  {
    Point first;
    Point second;
    Point third;
  };

  Point getVector(const Point & lhs, const Point & rhs)
  {
    return Point{ rhs.x - lhs.x, rhs.y - lhs.y };
  }

  long long getCrossProduct(const Point & lhs, const Point & rhs)
  {
    return static_cast< long long >(lhs.x) * rhs.y - static_cast< long long >(lhs.y) * rhs.x;
  }

  long long getCrossProduct(const Point & first, const Point & second, const Point & third)
  {
    return getCrossProduct(getVector(first, second), getVector(first, third));
  }

  long long getDotProduct(const Point & lhs, const Point & rhs)
  {
    return static_cast< long long >(lhs.x) * rhs.x + static_cast< long long >(lhs.y) * rhs.y;
  }

  bool isBetween(int value, int lhs, int rhs)
  {
    return std::min(lhs, rhs) <= value && value <= std::max(lhs, rhs);
  }

  Segment getSegment(const Polygon & polygon, size_t index)
  {
    return Segment{ polygon.points[index], polygon.points[(index + 1) % polygon.points.size()] };
  }

  std::vector< Segment > getSegments(const Polygon & polygon)
  {
    std::vector< size_t > indexes(polygon.points.size());
    std::iota(indexes.begin(), indexes.end(), 0);
    std::vector< Segment > segments(indexes.size());
    std::transform(indexes.begin(), indexes.end(), segments.begin(),
                  std::bind(getSegment, std::cref(polygon), _1));
    return segments;
  }

  bool isPointOnSegment(const Point & point, const Segment & segment)
  {
    return getCrossProduct(segment.first, segment.second, point) == 0
            && isBetween(point.x, segment.first.x, segment.second.x)
            && isBetween(point.y, segment.first.y, segment.second.y);
  }

  bool areBoxesIntersected(const Segment & lhs, const Segment & rhs)
  {
    return std::max(std::min(lhs.first.x, lhs.second.x), std::min(rhs.first.x, rhs.second.x))
        <= std::min(std::max(lhs.first.x, lhs.second.x), std::max(rhs.first.x, rhs.second.x))
        && std::max(std::min(lhs.first.y, lhs.second.y), std::min(rhs.first.y, rhs.second.y))
        <= std::min(std::max(lhs.first.y, lhs.second.y), std::max(rhs.first.y, rhs.second.y));
  }

  bool areSegmentsIntersected(const Segment & lhs, const Segment & rhs)
  {
    const long long lhsFirst = getCrossProduct(lhs.first, lhs.second, rhs.first);
    const long long lhsSecond = getCrossProduct(lhs.first, lhs.second, rhs.second);
    const long long rhsFirst = getCrossProduct(rhs.first, rhs.second, lhs.first);
    const long long rhsSecond = getCrossProduct(rhs.first, rhs.second, lhs.second);
    return areBoxesIntersected(lhs, rhs)
        && lhsFirst * lhsSecond <= 0
        && rhsFirst * rhsSecond <= 0;
  }

  bool intersectsWithAny(const Segment & segment, const std::vector< Segment > & segments)
  {
    return std::any_of(segments.begin(), segments.end(),
        std::bind(areSegmentsIntersected, std::cref(segment), _1));
  }

  bool isPointOnBoundary(const Point & point, const Polygon & polygon)
  {
    const std::vector< Segment > segments = getSegments(polygon);
    return std::any_of(segments.begin(), segments.end(),
        std::bind(isPointOnSegment, std::cref(point), _1));
  }

  bool isRayIntersected(const Point & point, const Segment & segment)
  {
    const Point & first = segment.first;
    const Point & second = segment.second;
    const bool crossesY = (first.y > point.y) != (second.y > point.y);
    const long long left = static_cast< long long >(point.x - first.x) * (second.y - first.y);
    const long long right = static_cast< long long >(second.x - first.x) * (point.y - first.y);
    return crossesY && ((second.y > first.y) ? (left < right) : (left > right));
  }

  bool isPointInsidePolygon(const Point & point, const Polygon & polygon)
  {
    if (isPointOnBoundary(point, polygon))
    {
      return true;
    }
    const std::vector< Segment > segments = getSegments(polygon);
    const size_t intersections = std::count_if(segments.begin(), segments.end(),
                                              std::bind(isRayIntersected,
                                              std::cref(point), _1));
    return intersections % 2 == 1;
  }

  bool hasPointInside(const Polygon & lhs, const Polygon & rhs)
  {
    return std::any_of(lhs.points.begin(), lhs.points.end(),
          std::bind(isPointInsidePolygon, std::placeholders::_1, std::cref(rhs)));
  }

  Triangle getTriangle(const Polygon & polygon, size_t index)
  {
    return Triangle{ polygon.points[0], polygon.points[index], polygon.points[index + 1] };
  }

  std::vector< Triangle > convertToTriangles(const Polygon & polygon)
  {
    std::vector< size_t > indexes(polygon.points.size() - 2);
    std::iota(indexes.begin(), indexes.end(), 1);
    std::vector< Triangle > triangles(indexes.size());
    std::transform(indexes.begin(), indexes.end(), triangles.begin(),
                  std::bind(getTriangle, std::cref(polygon), _1));
    return triangles;
  }

  long long getTriangleDoubleArea(const Triangle & triangle)
  {
    return std::abs(getCrossProduct(triangle.first, triangle.second, triangle.third));
  }

  std::vector< long long > convertToDoubleAreas(const std::vector< Triangle > & triangles)
  {
    std::vector< long long > areas(triangles.size());
    std::transform(triangles.begin(), triangles.end(), areas.begin(), getTriangleDoubleArea);
    return areas;
  }

  long long sumDoubleAreas(const std::vector< long long > & areas)
  {
    return std::accumulate(areas.begin(), areas.end(), 0LL);
  }

  bool isRightAngle(const Polygon & polygon, size_t index)
  {
    const size_t size = polygon.points.size();
    const Point & prev = polygon.points[(index + size - 1) % size];
    const Point & cur = polygon.points[index];
    const Point & next = polygon.points[(index + 1) % size];
    return getDotProduct(getVector(cur, prev), getVector(cur, next)) == 0;
  }

  bool operator==(const Point & lhs, const Point & rhs)
  {
    return lhs.x == rhs.x && lhs.y == rhs.y;
  }

  bool operator==(const Polygon & lhs, const Polygon & rhs)
  {
    return lhs.points.size() == rhs.points.size()
          && std::equal(lhs.points.begin(), lhs.points.end(), rhs.points.begin());
  }

  double getArea(const Polygon & polygon)
  {
    const std::vector< Triangle > triangles = convertToTriangles(polygon);
    const std::vector< long long > areas = convertToDoubleAreas(triangles);
    const long long doubleArea = sumDoubleAreas(areas);
    return doubleArea / 2.0;
  }

  bool isRectangle(const Polygon & polygon)
  {
    if (polygon.points.size() != 4)
    {
      return false;
    }
    std::vector< size_t > indexes(polygon.points.size());
    std::iota(indexes.begin(), indexes.end(), 0);
    return std::all_of(indexes.begin(), indexes.end(),
          std::bind(isRightAngle, std::cref(polygon), _1));
  }

  bool areIntersected(const Polygon & lhs, const Polygon & rhs)
  {
    const std::vector< Segment > lhsSegments = getSegments(lhs);
    const std::vector< Segment > rhsSegments = getSegments(rhs);
    return std::any_of(lhsSegments.begin(), lhsSegments.end(),
            std::bind(intersectsWithAny, _1, std::cref(rhsSegments)))
                    || hasPointInside(lhs, rhs)
                    || hasPointInside(rhs, lhs);
  }
}
