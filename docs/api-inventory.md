# 插件接口清单

由 `tools/Generate-ApiInventory.ps1` 根据公开头文件生成。分组仅按名称归类，调用语义见 `architecture-baseline.md`。

声明数量 157。行号对应 include/rp_3d_plugin_interface.h。

## 生命周期

| 接口 | 头文件行号 |
|---|---|
| `rpEngineAttachWindow` | 61 |
| `rpEngineAttachWindowEnvThread` | 65 |
| `rpEngineCreateWindow` | 30 |
| `rpEngineCreateWindowEnvThread` | 38 |
| `rpEngineCreateWindowLoop` | 34 |
| `rpEngineExit` | 1217 |
| `rpEngineGetThreadIsEnd` | 53 |
| `rpEngineGetWindow` | 42 |
| `rpEngineInit3dPlugin` | 23 |
| `rpEngineReleaseResource` | 46 |

## 创建与加载

| 接口 | 头文件行号 |
|---|---|
| `rpEngineAddArcWithPose` | 386 |
| `rpEngineAddArrow` | 440 |
| `rpEngineAddBezierCurve` | 497 |
| `rpEngineAddBoundingBox` | 1498 |
| `rpEngineAddChinaText` | 660 |
| `rpEngineAddCircleWithNormal` | 332 |
| `rpEngineAddConeWithNormal` | 405 |
| `rpEngineAddCoordinate` | 590 |
| `rpEngineAddCube` | 283 |
| `rpEngineAddCubeXYZ` | 300 |
| `rpEngineAddCylinder` | 423 |
| `rpEngineAddGrid` | 542 |
| `rpEngineAddLine` | 179 |
| `rpEngineAddModel` | 455 |
| `rpEngineAddMultiPoint` | 144 |
| `rpEngineAddMultiPointByType` | 154 |
| `rpEngineAddNurbsCurve` | 484 |
| `rpEngineAddPoint` | 122 |
| `rpEngineAddPointByXYZRGB` | 114 |
| `rpEngineAddPolyline` | 191 |
| `rpEngineAddRingWithNormal` | 349 |
| `rpEngineAddSectorWithNormal` | 367 |
| `rpEngineAddSingleLine` | 166 |
| `rpEngineAddSinglePoint` | 98 |
| `rpEngineAddSinglePointByType` | 109 |
| `rpEngineAddSingleTriangle` | 213 |
| `rpEngineAddSphere` | 317 |
| `rpEngineAddStl` | 469 |
| `rpEngineAddStlFile` | 466 |
| `rpEngineAddSurfaceWithNormal` | 243 |
| `rpEngineAddSurfaceWithNormalAndAxis` | 264 |
| `rpEngineAddText` | 648 |
| `rpEngineAddTriangle` | 227 |
| `rpEngineLoadMesh` | 604 |
| `rpEngineLoadMeshNormal` | 614 |
| `rpEngineLoadMeshWithIndex` | 625 |
| `rpEngineLoadMeshWithNormal` | 636 |
| `rpEngineLoadPointCloud` | 133 |

## 变换与绑定

| 接口 | 头文件行号 |
|---|---|
| `rpEngineAppendBindObj` | 1165 |
| `rpEngineBindObjs` | 1156 |
| `rpEngineMoveObject` | 813 |
| `rpEngineMoveObjectRef` | 825 |
| `rpEngineMoveObjectXYZ` | 816 |
| `rpEngineObjectScale` | 899 |
| `rpEngineRemoveBindObj` | 1174 |
| `rpEngineRotateCallback` | 1250 |
| `rpEngineRotateObject` | 853 |
| `rpEngineRotateObjectRef` | 863 |
| `rpEngineRotateObjectX` | 872 |
| `rpEngineRotateObjectY` | 881 |
| `rpEngineRotateObjectZ` | 890 |
| `rpEngineSetObjectMatrix` | 995 |
| `rpEngineSetObjectMatrixByType` | 1006 |
| `rpEngineSetObjectMatrixRef` | 1025 |
| `rpEngineSetParentId` | 1284 |
| `rpEngineUnbindObjs` | 1183 |
| `rpEngineUnbindObjsByBaseId` | 1191 |

## 查询与设置

| 接口 | 头文件行号 |
|---|---|
| `rpEngineGetCameraLocation` | 922 |
| `rpEngineGetCameraMatrix` | 968 |
| `rpEngineGetCameraTarget` | 936 |
| `rpEngineGetCameraZoom` | 950 |
| `rpEngineGetCurrentItemId` | 1099 |
| `rpEngineGetHorizonGridVisibility` | 1124 |
| `rpEngineGetLastestId` | 1417 |
| `rpEngineGetObjectColor` | 747 |
| `rpEngineGetObjectData` | 1302 |
| `rpEngineGetObjectMatrix` | 1015 |
| `rpEngineGetObjectName` | 501 |
| `rpEngineGetObjectSelected` | 1141 |
| `rpEngineGetObjectVisible` | 804 |
| `rpEngineGetObjPosition` | 1108 |
| `rpEngineGetObjType` | 1200 |
| `rpEngineGetParentId` | 1292 |
| `rpEngineGetRefPose` | 843 |
| `rpEngineGetSelectedObjeId` | 908 |
| `rpEngineGetTransparency` | 793 |
| `rpEngineGetVersion` | 81 |
| `rpEngineGetViewMode` | 986 |
| `rpEngineObjectDelete` | 520 |
| `rpEngineObjectDeleteAll` | 527 |
| `rpEngineSet3DOperatorMode` | 1367 |
| `rpEngineSet3DOperatorVisible` | 1410 |
| `rpEngineSet3DViewOrthoDislay` | 1506 |
| `rpEngineSetAdsordable` | 1332 |
| `rpEngineSetAdsordDistance` | 1316 |
| `rpEngineSetAllRenderable` | 1384 |
| `rpEngineSetAnimationInfo` | 1048 |
| `rpEngineSetCameraLocation` | 915 |
| `rpEngineSetCameraMatrix` | 959 |
| `rpEngineSetCameraTarget` | 929 |
| `rpEngineSetCameraUp` | 975 |
| `rpEngineSetCameraZoom` | 942 |
| `rpEngineSetCapturePointEnable` | 1464 |
| `rpEngineSetCoorCanbeAdsorded` | 1342 |
| `rpEngineSetDisplayType` | 1491 |
| `rpEngineSetDrawFrameRate` | 1392 |
| `rpEngineSetGridSize` | 562 |
| `rpEngineSetHighLightColor` | 1445 |
| `rpEngineSetHorizonGridSize` | 577 |
| `rpEngineSetHorizonGridVisibility` | 1116 |
| `rpEngineSetLineDotted` | 716 |
| `rpEngineSetLineThickness` | 707 |
| `rpEngineSetMeasureToolEnableType` | 1274 |
| `rpEngineSetMeshFeaturePoints` | 1455 |
| `rpEngineSetObjectColor` | 724 |
| `rpEngineSetObjectColorRGBA` | 759 |
| `rpEngineSetObjectRenderMode` | 782 |
| `rpEngineSetObjectsColor` | 735 |
| `rpEngineSetObjectSelected` | 1133 |
| `rpEngineSetObjectsSelectable` | 1402 |
| `rpEngineSetObjectVisible` | 802 |
| `rpEngineSetObjName` | 1518 |
| `rpEngineSetObjType` | 1209 |
| `rpEngineSetPointSize` | 698 |
| `rpEngineSetRefPose` | 834 |
| `rpEngineSetRenderable` | 1376 |
| `rpEngineSetRenderDepthParameter` | 1473 |
| `rpEngineSetRenderMode` | 773 |
| `rpEngineSetRenderXrayParameter` | 1483 |
| `rpEngineSetRobotJoint` | 1058 |
| `rpEngineSetSceneBackgroundColor` | 1092 |
| `rpEngineSetSnapDistance` | 1084 |
| `rpEngineSetSurfaceCaptureAble` | 1359 |
| `rpEngineSetTextPosition` | 670 |
| `rpEngineSetTextSize` | 688 |
| `rpEngineSetTextString` | 679 |
| `rpEngineSetTransparency` | 791 |
| `rpEngineSetViewMode` | 983 |
| `rpEngineSetWindowPos` | 78 |
| `rpEngineSetWindowSize` | 75 |
| `rpEngineSetWindowVisible` | 89 |
| `rpEngineUpdateData` | 1437 |
| `rpEngineUpdateLine` | 204 |
| `rpEngineUpdateWindowSize` | 72 |

## 交互与其他

| 接口 | 头文件行号 |
|---|---|
| `rpEngineClearObjectSelected` | 1147 |
| `rpEngineEnableAdsord` | 1309 |
| `rpEngineEnableCreateCoordinateSys` | 1323 |
| `rpEngineEnableRenderLoop` | 1226 |
| `rpEngineEnableSurfaceCapture` | 1350 |
| `rpEngineFrameSelectCallBack` | 1266 |
| `rpEngineMouseButtonCallBack` | 1242 |
| `rpEnginePointSelectCallBack` | 1234 |
| `rpEngineResetRobotJoint` | 1061 |
| `rpEngineScreenShot` | 1427 |
| `rpEngineSurfaceCaptureCallback` | 1258 |
| `rpEngineZoomExtents` | 1068 |
| `rpEngineZoomSelected` | 1075 |

