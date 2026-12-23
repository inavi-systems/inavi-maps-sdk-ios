//
//  InaviMapView.h
//
//  ⓒ 2019-2026. iNavi Systems Corp. All rights reserved.
//

#import <UIKit/UIKit.h>

#import "INVFoundation.h"

NS_ASSUME_NONNULL_BEGIN

@class INVMapCamera;

@class INVImage;
@class INVCameraPosition;
@class INVCameraUpdate;
@class INVProjection;
@class INVLatLngBounds;
@class INVMapOptions;
@class INVLocationIcon;
@class INVMapStyle;
@class INVPoi;
@class INVFloor;
@class INVPlace;

@protocol INVMapViewDelegate;

/**
 사용자의 위치 추적 모드를 정의하는 열거형.
 */
typedef NS_ENUM(NSUInteger, INVUserTrackingMode) {
    
    /**
     사용자 위치 추적을 사용하지 않는 모드.<br>
     이전에 기록된 사용자의 위치가 초기화되며, 위치와 베어링이 갱신되지 않습니다.
     */
    INVUserTrackingModeNone = 0,
    
    /**
     사용자 위치가 추적되지만 카메라는 변경되지 않는 모드.
     */
    INVUserTrackingModeNoTracking,
    
    /**
     사용자 위치가 추적되고 그에 따른 카메라의 위치가 변경되는 모드.
     */
    INVUserTrackingModeTracking,
    
    /**
     사용자 위치가 추적되고 그에 따른 카메라의 위치와 베어링이 변경되는 모드.
     */
    INVUserTrackingModeTrackingCompass,
};

/**
 위치를 정의하는 열거형.
 */
typedef NS_ENUM(NSUInteger, INVPosition) {
    /** 지도의 왼쪽 상단에 위치합니다. */
    INVPositionTopLeft = 0,
    /** 지도의 오른쪽 상단에 위치합니다. */
    INVPositionTopRight,
    /** 지도의 왼쪽 하단에 위치합니다. */
    INVPositionBottomLeft,
    /** 지도의 오른쪽 하단에 위치합니다. */
    INVPositionBottomRight,
};

/**
 지원하는 지도의 유형 열거형.
 */
typedef NS_ENUM(NSInteger, INVMapType) {
    /** 일반 지도 유형. */
    INVMapTypeNormal = 0,
    /** 하이브리드 지도 유형. */
    INVMapTypeHybrid,
    /** 항공 지도 유형. */
    INVMapTypeSatellite,
    /** 일반 지도(지형도) 유형. */
    INVMapTypeNormalWithHillshade,
    /** 하이브리드 지도(지형도) 유형. */
    INVMapTypeHybridWithHillshade,
    /** 항공 지도(지형도) 유형. */
    INVMapTypeSatelliteWithHillshade,
};


/**
 아이나비 지도를 정의하는 뷰 클래스.<br>
 해당 클래스를 서브 뷰로 추가하여 지도를 표출할 수 있습니다.
 */

INV_EXPORT
IB_DESIGNABLE
@interface InaviMapView : UIView

#pragma mark Creating Instances

/**
 지정된 프레임 크기로 지도 뷰의 인스턴스를 생성합니다.

 @param frame 사용자 지정 프레임 크기.
 @return `InaviMapView` 인스턴스.
 */
- (instancetype)initWithFrame:(CGRect)frame;


/**
 지정된 프레임 크기와 지도의 기본 옵션을 지정하여 지도 뷰의 인스턴스를 생성합니다.
 
 @param frame 사용자 지정 프레임 크기.
 @param options 지도의 기본 옵션.
 @return `InaviMapView` 인스턴스.
 */
- (instancetype)initWithFrame:(CGRect)frame options:(INVMapOptions *)options;


/**
 지정된 프레임 크기, 기본 옵션과 Delegate를 지정하여 지도 뷰의 인스턴스를 생성합니다.
 
 @param frame 사용자 지정 프레임 크기.
 @param options 지도의 기본 옵션.
 @param delegate `InaviMapView`의 Delegate.
 @return `InaviMapView` 인스턴스.
 */
- (instancetype)initWithFrame:(CGRect)frame options:(nullable INVMapOptions *)options delegate:(nonnull id<INVMapViewDelegate>)delegate;


#pragma mark Accessing the Delegate

/**
 `InaviMapView`의 Delegate.

 지도 뷰의 Delegate를 이용해 지도의 표출이나, 화면 갱신 여부 등의 메시지를 전달합니다.
 */

@property(nonatomic, weak, nullable) IBOutlet id<INVMapViewDelegate> delegate;

#pragma mark Configuring the Map’s Appearance

/**
 지도의 최소 줌 레벨.

 기본값은 `1`입니다.
 */
@property (nonatomic) IBInspectable double minimumZoomLevel;

/**
 지도의 최대 줌 레벨.

 기본값은 `20`입니다.
 */
@property (nonatomic) IBInspectable double maximumZoomLevel;

/**
 지도의 최소 기울기 각도. (도 단위)

 기본값은 `0`입니다.
 */
@property (nonatomic) IBInspectable double minimumTilt;

/**
 지도의 최대 기울기 각도. (도 단위)

 기본값은 `60`입니다.
 */
@property (nonatomic) IBInspectable double maximumTilt;


/**
 지도 심벌의 크기. (배율 단위)
 `0.0` ~ `2.0` 값을 지원하며 `1.5`으로 설정하면 지도 심벌이 `1.5`배의 크기로 표출됩니다.

 기본값은 `1.0`입니다.
 */
@property (nonatomic) IBInspectable double symbolScale;

/**
 지도 표기 언어 코드.

 지도 텍스트(POI/도로/지명 라벨)에 적용됩니다.
 지원 언어 코드는 `"ko"`, `"en"`, `"ja"`, `"zh"`이며, 그 외 코드를 전달하면 기본 언어(`"ko"`)로 표시됩니다.

 기본값은 시스템 기본 언어 코드입니다.
 */
@property (nonatomic, copy) IBInspectable NSString *language;

/**
 지도 이동을 제한하는 `INVLatLngBounds` 영역.
 
 `nil`로 설정할 경우 제한이 해제됩니다.
 */
@property (nonatomic, nullable) INVLatLngBounds *constraintBounds;

/**
 지도 영역 중심에 대한 카메라 위치.
 */
@property (nonatomic) INVCameraPosition *cameraPosition;

/**
 이 지도에 대한 `INVProjection` 객체.
 */
@property (nonatomic, readonly) INVProjection *projection;

/**
 지도의 패딩. 패딩에 해당하는 부분은 지도의 콘텐츠 영역에서 제외됩니다.
 */
@property (nonatomic, assign) UIEdgeInsets contentInset;

/**
 지도 영역에 대한 `INVLatLngBounds`.
 */
@property (nonatomic, readonly, copy) INVLatLngBounds *contentBounds;

/**
 축척 바 표출 여부.

 기본값은 `YES`입니다.
 */
@property (nonatomic, assign) IBInspectable BOOL showScaleBar;

/**
 나침반 표출 여부.

 기본값은 `YES`입니다.
 */
@property(nonatomic, assign) IBInspectable BOOL showCompass;

/**
 줌 컨트롤 표출 여부.

 기본값은 `NO`입니다.
 */
@property (nonatomic) IBInspectable BOOL showZoomControl;

/**
 현위치 버튼 표출 여부.

 기본값은 `NO`입니다.
 */
@property (nonatomic) IBInspectable BOOL showLocationButton;

/**
 로고의 위치.

 기본값은 `INVPositionBottomLeft`입니다.
 */
@property (nonatomic, assign) INVPosition logoViewPosition;

/**
 로고의 마진  (pt 단위).

 기본값은 `(8, 8)`입니다.
 */
@property (nonatomic, assign) CGPoint logoViewMargins;


/**
 지도에 적용할 커스텀 지도 스타일.

 적용하려는 지도 스타일이 `INVMapSdk.savedCustomMapStyles`에 존재하지 않거나 `nil`로 설정할 경우 기본 지도 스타일이 적용됩니다.

 커스텀 스타일 적용 시 건물 3D 효과, 셰이프 전역 Z 인덱스, 지도 심볼 Scale 기능은 제한적으로 지원되거나 지원되지 않습니다. 추후 업데이트를 통해 지원될 예정입니다.

 기본값은 `nil`입니다.
 */
@property (nonatomic, strong, nullable) INVMapStyle* customMapStyle;

/**
 지도의 유형.

 기본값은 `INVMapTypeNormal`입니다.
 */
@property(nonatomic) INVMapType mapType;

#pragma mark Displaying the User’s Location

/**
 위치 추적 모드.

 @see `INVUserTrackingMode`
 */
@property (nonatomic, assign) INVUserTrackingMode userTrackingMode;

/**
 현위치 아이콘.
 */
@property (readonly, strong, nonatomic) INVLocationIcon * _Nonnull locationIcon;

#pragma mark Configuring How the User Interacts with the Map

/**
 지도 줌 제스처 사용 여부를 나타내는 속성.

 기본값은 `YES`입니다.
 */
@property(nonatomic, getter=isZoomGesturesEnabled) IBInspectable BOOL zoomGesturesEnabled;

/**
 지도 스크롤 제스처 사용 여부를 나타내는 속성.

 기본값은 `YES`입니다.
 */
@property(nonatomic, getter=isScrollGesturesEnabled) IBInspectable BOOL scrollGesturesEnabled;

/**
 지도 회전 제스처 사용 여부를 나타내는 속성.

 기본값은 `YES`입니다.
 */
@property(nonatomic, getter=isRotateGesturesEnabled) IBInspectable BOOL rotateGesturesEnabled;

/**
 지도 기울기 제스처 사용 여부를 나타내는 속성.

 기본값은 `YES`입니다.
 */
@property(nonatomic, getter=isTiltGesturesEnabled) IBInspectable BOOL tiltGesturesEnabled;

/**
 줌 또는 회전 제스처 시 기준점을 지도 중심으로 할지 여부를 나타내는 속성.
 
 값이 `YES`이면 지도 중심을 기준으로, `NO`이면 제스처 하는 위치를 기준으로 줌 또는 회전이 됩니다.<br>
 기본값은 `NO` 입니다.
 */
@property(nonatomic, getter=isFocalPointCenter) IBInspectable BOOL focalPointCenter;


/**
 로고 클릭 시 SDK 정보 팝업 표출 여부를 나타내는 속성.
 
 비활성화 시 별도의 페이지에 아이나비 지도 SDK의 오픈 소스 라이선스와 법적 고지를 제공해야 합니다.<br>
 기본값은 `YES`입니다.
 
 @see `+[INVMapSdk presentLicenseViewController]`<br>`+[INVMapSdk presentLegalNoticeViewController]`
 */
@property(nonatomic, getter=isLogoClickEnabled) IBInspectable BOOL logoClickEnabled;


/**
 지도 애니메이션 마찰 계수 입니다.
 값의 범위는 `0~1`이며, 계수가 클수록 마찰이 강해집니다.
 
 기본값은 `UIScrollViewDecelerationRateNormal`입니다.
 */
@property(nonatomic) CGFloat decelerationRate;
#pragma mark Manipulating the Viewpoint

/**
 카메라를 이동합니다.
 
 @param cameraUpdate `INVCameraUpdate` 객체.
 */
- (void)moveCamera:(INVCameraUpdate *)cameraUpdate;

/**
 카메라를 이동합니다.
 카메라 이동이 완료되거나 취소되었을 경우 `completion` 블록이 호출됩니다.
 
 @param cameraUpdate `INVCameraUpdate` 객체.
 @param completion   카메라 이동이 완료되었을 때 호출되는 콜백 블록. (완료 전에 다른 지도 조작으로 취소 여부를 isCancelled로 전달합니다.)
 */
- (void)moveCamera:(INVCameraUpdate *)cameraUpdate completion:(nullable void (^)(BOOL isCancelled))completion;

/**
 현재 진행 중인 지도 이동 애니메이션을 취소합니다.
 */
- (void)cancelTransitions;


/**
 특정 `INVLatLngBounds` 전체 영역이 보이는 중심 좌표와 줌 레벨을 포함하는 `INVCameraPosition` 객체를 반환합니다.

 @param bounds `INVLatLngBounds` 객체.
 @return `INVCameraPosition` 객체.
*/
- (INVCameraPosition *)cameraFitBounds:(INVLatLngBounds*)bounds;

/**
 특정 `INVLatLngBounds` 전체 영역이 보이는 중심 좌표와 줌 레벨을 포함하는 `INVCameraPosition` 객체를 반환합니다.

 @param bounds `INVLatLngBounds` 객체.
 @param insets 패딩 값. (pt 단위)
 @return `INVCameraPosition` 객체.
*/
- (INVCameraPosition *)cameraFitBounds:(INVLatLngBounds*)bounds insets:(UIEdgeInsets)insets;


/**
 지도에 등록된 모든 셰이프를 지도에서 제거합니다.

 @see `INVShape.mapView`
*/
- (void)clearShapes;

/**
 특정 화면 영역에 표출되는 POI의 정보를 `INVPoi` 객체 Array로 반환합니다.
 
 @param rect 화면 영역.
 @return `INVPoi` 객체 Array.
*/
- (NSArray<INVPoi*> *)pickPois:(CGRect)rect;

#pragma mark Indoor Map

/**
 실내지도 활성화 여부를 나타내는 속성.

 활성화하면 카메라 위치와 줌에 따라 자동으로 표출됩니다.
 `setIndoorPlace:floorId:`로 장소를 지정한 동안에는 수동으로, 지정한 장소가 계속 표출됩니다.

 기본값은 `YES`입니다.
 */
@property(nonatomic, getter=isIndoorMapEnabled) IBInspectable BOOL indoorMapEnabled;

/**
현재 표출중인 실내지도에서 전달된 층으로 변경합니다.
아래와 같은 조건에서는 층이 변경되지 않습니다:
- 현재 표출중인 실내지도가 없는 경우
- 층을 찾을 수 없는 경우

@param floor 설정할 층 정보.
*/
- (void)setIndoorFloor:(INVFloor * _Nonnull)floor;

/**
실내지도를 제공하는 전체 장소와 각 장소의 층을 조회합니다.

장소 정보를 이미 받았으면 바로, 아니면 받은 뒤에 메인 스레드에서 `completion`을 한 번 호출합니다.

@param completion 전체 장소 목록을 전달받는 블록.
*/
- (void)getIndoorPlacesWithCompletion:(void (^)(NSArray<INVPlace *> *places))completion NS_SWIFT_DISABLE_ASYNC;

/**
실내지도로 표출할 장소와 층을 지정합니다.

실내지도는 기본적으로 자동이며, 카메라 위치와 줌에 따라 장소가 표출되거나 숨겨집니다.
장소를 직접 지정하면 수동으로 바뀌어, 카메라와 관계없이 지정한 장소가 계속 표출됩니다.
`placeId`에 `nil`을 전달하면 지정이 해제되고 자동으로 돌아갑니다. 카메라는 이동하지 않습니다.

- `indoorMapEnabled`가 `NO`이면 표출되지 않으며, 다시 `YES`로 바꾸면 지정한 장소가 표출됩니다.
- 실내지도 데이터가 제공되는 줌보다 축소하거나 실내지도를 지원하지 않는 지도 스타일이면 화면에 보이지 않지만, 지정은 유지됩니다.
- 장소나 층을 찾을 수 없으면 무시하고 현재 상태를 유지합니다.
- 장소 정보를 받기 전에 지정하면 받은 뒤에 표출됩니다. 이때 장소나 층을 찾을 수 없으면 자동으로 돌아갑니다.

@param placeId 표출할 장소 ID. `nil`이면 지정을 해제합니다.
@param floorId 표출할 층 ID. `nil`이면 마지막으로 선택한 층, 없으면 기본 층을 표출합니다.
*/
- (void)setIndoorPlace:(nullable NSNumber *)placeId floorId:(nullable NSString *)floorId;

@end

NS_ASSUME_NONNULL_END
