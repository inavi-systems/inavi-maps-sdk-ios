//
//  INVPlace.h
//
//  ⓒ 2019-2026. iNavi Systems Corp. All rights reserved.
//

#import "INVFoundation.h"

@class INVFloor;

NS_ASSUME_NONNULL_BEGIN
/**
 실내 지도에서 장소를 표현하는 모델 객체.
 */
INV_EXPORT
@interface INVPlace : NSObject

/**
 실내 지도에서 장소 식별자.
 */
@property (nonatomic, assign, readonly) NSInteger placeId;

/**
 실내 지도에서 장소 명칭.
 */
@property (nonatomic, strong, readonly) NSString *name;

/**
 장소의 전체 층 목록. 층 정보가 없으면 빈 배열입니다.
 */
@property (nonatomic, strong, readonly) NSArray<INVFloor *> *floors;
@end

NS_ASSUME_NONNULL_END
